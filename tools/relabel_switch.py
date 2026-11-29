"""Relabels the `case`s of a C function's switch statements so each jump table sends every value to the body the ROM does.

    cd source
    python3 tools/relabel_switch.py FUNC [FUNC...]      (after a full build; then rebuild and run tools/check_rodata.py)

A function's code can be byte-identical while its source maps case values to the wrong bodies, because build.py uses the
ROM's table and never looks at the one the compiler made. The code fixes where each body starts, so the repair is: for every
table index, find the body at the ROM's target address and give it that case value (lowest case value + index). The
bodies and their order are not touched. A function is only rewritten when every table resolves; otherwise it says why.

Two more repairs it makes: a body that is only `break;` and that no table entry reaches is removed, and a ROM target in
the middle of a body gets a new `case` there (the original fell through into it). The place for such a new case comes
from the compiler's line numbers, which can be one statement early: after any run, rebuild and run
tools/check_rodata.py, and move the new `case` down a statement if that function is still listed.
`--explain FUNC` prints the tables (C and ROM) and the cases; `--lines FUNC OFFSET...` the source line of a code offset."""
import json, re, struct, subprocess, sys
from pathlib import Path

root = Path(__file__).resolve().parent.parent
tc = Path.home() / ".local/share/decompnet/toolchains/binutils-mips"
OD = str(tc / "mips-ps2-decompals-objdump")
B = json.loads((root / "build.json").read_text())
rom = (root / B["image"]).read_bytes()


OVERLAY = None  # the overlay of the function being worked on (None: main)


def rom_of(vram):
    """Where an address is in the ROM: overlays share addresses, so only main and the function's own overlay count."""
    for seg in B["segments"]:
        if seg.get("vram") and seg.get("end") and seg.get("overlay", OVERLAY) == OVERLAY:
            if seg["vram"] <= vram < seg["vram"] + seg["end"] - seg["start"]:
                return seg["start"] + vram - seg["vram"]
    raise SystemExit(f"{vram:#x} is not in main or overlay {OVERLAY}")


def set_overlay(f):
    global OVERLAY
    OVERLAY = next((s.get("overlay") for s in B["segments"] if s.get("end") and s["start"] <= f["rom"] < s["end"]), None)


def table_runs(obj):
    s = subprocess.run([OD, "-s", "-j", ".rodata", obj], capture_output=True, text=True).stdout
    data = bytearray()
    for line in s.splitlines():
        m = re.match(r"\s+([0-9a-f]+) ((?:[0-9a-f]{1,8} ?){1,4})", line)
        if m:
            raw = bytes.fromhex(m.group(2).replace(" ", ""))
            data[int(m.group(1), 16):int(m.group(1), 16) + len(raw)] = raw
    offs = sorted(int(m.group(1), 16) for m in re.finditer(r"^([0-9a-f]+) R_MIPS_32\s+\.text", subprocess.run(
        [OD, "-r", "-j", ".rodata", obj], capture_output=True, text=True).stdout, re.M))
    runs = []
    for o in offs:
        if runs and runs[-1][0] + 4 * len(runs[-1][1]) == o:
            runs[-1][1].append(struct.unpack(">I", bytes(data[o:o + 4]))[0])
        else:
            runs.append((o, [struct.unpack(">I", bytes(data[o:o + 4]))[0]]))
    return runs


def match_close(text, i, open_ch, close_ch):
    depth = 0
    while i < len(text):
        ch = text[i]
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2; continue
        if text.startswith("//", i):
            i = text.index("\n", i); continue
        if ch in "\"'":
            q = ch; i += 1
            while text[i] != q:
                i += 2 if text[i] == "\\" else 1
        elif ch == open_ch:
            depth += 1
        elif ch == close_ch:
            depth -= 1
            if depth == 0:
                return i
        i += 1
    raise ValueError("unbalanced")


def find_switches(text):
    out = []
    for m in re.finditer(r"\bswitch\s*\(", text):
        p = match_close(text, m.end() - 1, "(", ")")
        o = text.index("{", p)
        out.append((o, match_close(text, o, "{", "}")))
    return out


def parse_groups(text, o, c):
    """Labels of this switch (at any block depth, but not those of a switch nested in it), grouped (consecutive labels
    share a body)."""
    nested = [(o2, c2) for o2, c2 in find_switches(text) if o < o2 and c2 < c]
    toks, i = [], o + 1
    while i < c:
        if text.startswith("/*", i):
            i = text.index("*/", i) + 2; continue
        span = next(((a, b) for a, b in nested if a <= i <= b), None)
        if span:
            i = span[1] + 1; continue
        m = re.compile(r"\bcase\s+([^:;{}]+?)\s*:").match(text, i) if text.startswith("case", i) else None
        if m:
            expr = re.sub(r"(?<=[0-9a-fA-F])[uUlL]+\b", "", m.group(1))
            ends = [ord(v) if isinstance(v, str) else int(v) for v in (eval(e, {}, {}) for e in expr.split("..."))]
            toks += [("case", i, m.end(), v) for v in range(ends[0], ends[-1] + 1)]  # (GCC's `case 1 ... 3:` is 3 cases)
            i = m.end(); continue
        m = re.compile(r"\bdefault\s*:").match(text, i) if text.startswith("default", i) else None
        if m:
            toks.append(("default", i, m.end(), None)); i = m.end(); continue
        i += 1
    groups = []
    for k, t in enumerate(toks):
        if groups and not text[groups[-1]["last_end"]:t[1]].strip():
            groups[-1]["toks"].append(t); groups[-1]["last_end"] = t[2]
        else:
            groups.append({"toks": [t], "last_end": t[2]})
    for k, g in enumerate(groups):
        g["start"] = g["toks"][0][1]
        g["body_end"] = groups[k + 1]["toks"][0][1] if k + 1 < len(groups) else c
        g["vals"] = [t[3] for t in g["toks"] if t[0] == "case"]
        g["default"] = any(t[0] == "default" for t in g["toks"])
    return groups


def fix(name):
    f = next(x for x in B["functions"] if x["name"] == name)
    c = f.get("c") or f"src/{f['seg']}/{name}.c"
    first = next(x for x in B["functions"] if (x.get("c") or f"src/{x['seg']}/{x['name']}.c") == c)
    base, own = first["vram"], f["own"][".rodata"]
    set_overlay(f)
    path = root / c
    text = path.read_text()
    runs = table_runs(str(root / "build" / Path(c).with_suffix(".o")))
    switches = [(o, cl, parse_groups(text, o, cl)) for o, cl in find_switches(text)]
    used, edits, inserts, lmap = set(), [], [], None
    starts = [0]
    for ln in text.splitlines(keepends=True):
        starts.append(starts[-1] + len(ln))

    def consistent(groups, ours_slice):
        vals = [v for g in groups for v in g["vals"]]
        if not vals or max(vals) - min(vals) + 1 != len(ours_slice):
            return None
        v0 = min(vals)
        addr_of, ok = {}, True
        for gi, g in enumerate(groups):
            for v in g["vals"]:
                a = ours_slice[v - v0]
                if addr_of.setdefault(gi, a) != a:
                    ok = False
        unl = {ours_slice[j] for j in range(len(ours_slice)) if j + v0 not in vals}
        if ok and len(unl) <= 1 and len(set(addr_of.values())) == len(addr_of):
            return v0, addr_of, unl
        return None

    for off, ours_all in runs:
        ours_all = [base + x for x in ours_all]
        pos = 0
        while pos < len(ours_all):  # adjacent tables come out of the object as one run: peel them off in source order
            hit = None
            for si, (o, cl, groups) in enumerate(switches):
                if si in used:
                    continue
                vals = [v for g in groups for v in g["vals"]]
                if not vals:
                    continue
                n = max(vals) - min(vals) + 1
                if pos + n > len(ours_all):
                    continue
                r = consistent(groups, ours_all[pos:pos + n])
                if r and (hit is None or n > hit[1]):  # (the longest fit: a short switch with no table of its own fits anywhere)
                    hit = (si, n) + r
            if not hit:
                return f"{name}: no switch matches the table at +{off + 4 * pos:#x} ({len(ours_all) - pos} entries left in the run)"
            si, n, v0, addr_of, unl = hit
            ours = ours_all[pos:pos + n]
            roff = rom_of(own) + off + 4 * pos
            theirs = list(struct.unpack(f">{n}I", rom[roff:roff + 4 * n]))
            if any(not (base - 0x4000 <= a < base + 0x4000) for a in theirs):
                return f"{name}: ROM table at +{off + 4 * pos:#x} does not look like code addresses (data mapping?)"
            pos += n
            used.add(si)
            groups = switches[si][2]
            by_addr = {a: gi for gi, a in addr_of.items()}
            default_addr = next(iter(unl)) if unl else next((addr_of[gi] for gi, g in enumerate(groups) if g["default"] and gi in addr_of), None)
            new = {gi: [] for gi in range(len(groups))}
            extra = {}
            o_, cl_ = switches[si][0], switches[si][1]

            def inside(a):
                """Where in the text the source line starting at address `a` begins, when that is inside this switch."""
                nonlocal lmap
                if lmap is None:
                    lmap = line_map(name)
                ln = lmap.get(a - base)
                return starts[ln - 1] if ln and o_ < starts[ln - 1] < cl_ else None
            for j, a in enumerate(theirs):
                if a in by_addr and a != default_addr:
                    new[by_addr[a]].append(v0 + j)
                elif a == default_addr:
                    continue
                elif a in extra:
                    extra[a].append(v0 + j)
                elif inside(a) is not None:  # a target in the middle of a body: a case the C doesn't have yet
                    extra[a] = [v0 + j]
                elif default_addr is None:
                    default_addr = a  # the first address no body claims: where unlabelled values go
                else:
                    return f"{name}: ROM target {a:#x} (index {j}) is not the start of any body"
            for gi, g in enumerate(groups):
                if not new[gi] and not g["default"]:
                    if text[g["last_end"]:g["body_end"]].strip() not in ("", "break;"):
                        return f"{name}: body {gi} of switch {si} would get no label"
                    new[gi] = None  # an empty body no table entry reaches: the original has no such case
            for a, vals in extra.items():
                at_ = inside(a)
                pad = text[at_:len(text)][:len(text[at_:]) - len(text[at_:].lstrip(" \t"))]
                inserts.append((at_ + len(pad), at_ + len(pad), " ".join(f"case {v}:" for v in vals) + "\n" + pad))
            # the table's first and last values stay explicit cases even when they go to the default body: they
            # set the table's range (and so the code's bounds check)
            edge = [v0 + j for j in (0, n - 1) if theirs[j] == default_addr]
            dgi = next((gi for gi, g in enumerate(groups) if g["default"]), None)
            if edge and dgi is None:
                return f"{name}: the table's first or last value goes to no body, and the switch has no default"
            if edge:
                new[dgi] = sorted(set(new[dgi]) | set(edge))
            edits.append((switches[si], new))
    # every replacement is computed on the untouched text and applied once, last first (switches can be nested)
    reps = []
    for (o, cl, groups), new in edits:
        for gi, g in enumerate(groups):
            if new[gi] is None:
                reps.append((g["start"], g["body_end"], ""))
                continue
            labels = [f"case {v}:" for v in sorted(new[gi])] + ([("default:")] if g["default"] else [])
            reps.append((g["start"], g["last_end"], " ".join(labels)))  # only the labels: bodies stay as they are
    reps += inserts
    for s, e, rep in sorted(reps, key=lambda x: -x[0]):
        text = text[:s] + rep + text[e:]
    path.write_text(text)
    return f"{name}: relabelled {len(edits)} switch(es)"


def explain(name):
    """Prints each table (C vs ROM, as offsets from the function) and each switch's groups of case values."""
    f = next(x for x in B["functions"] if x["name"] == name)
    c = f.get("c") or f"src/{f['seg']}/{name}.c"
    first = next(x for x in B["functions"] if (x.get("c") or f"src/{x['seg']}/{x['name']}.c") == c)
    base, own = first["vram"], f["own"][".rodata"]
    set_overlay(f)
    text = (root / c).read_text()
    for off, ours in table_runs(str(root / "build" / Path(c).with_suffix(".o"))):
        theirs = struct.unpack(f">{len(ours)}I", rom[rom_of(own) + off:rom_of(own) + off + 4 * len(ours)])
        print(f"table +{off:#x} ({len(ours)} entries)")
        print("  C  :", " ".join(f"{x:x}" for x in ours))
        print("  ROM:", " ".join(f"{x - base:x}" for x in theirs))
    for k, (o, cl) in enumerate(find_switches(text)):
        gs = parse_groups(text, o, cl)
        print(f"switch {k} (line {text[:o].count(chr(10)) + 1}):", "; ".join(
            ("default " if g["default"] else "") + ",".join(map(str, g["vals"])) for g in gs))


def line_map(name):
    """{offset from the function's start: source line whose code starts there}: compiles with -g (same code) to learn it."""
    import tempfile
    from decompnet import toolchains
    from decompnet.project import compiler_config, compiler_for
    f = next(x for x in B["functions"] if x["name"] == name)
    c = f.get("c") or f"src/{f['seg']}/{name}.c"
    first = next(x for x in B["functions"] if (x.get("c") or f"src/{x['seg']}/{x['name']}.c") == c)
    base = first["vram"]
    body = re.sub(r'^\s*#include "common.h"\s*$', "", (root / c).read_text(), count=1, flags=re.M)
    tmp = Path(tempfile.mkdtemp())
    (tmp / "u.c").write_text((root / "include" / "common.h").read_text() + "\n#line 1 \"u.c\"\n" + body)
    cfg = compiler_config(root, {"compiler": compiler_for(B, f["vram"])})
    cmd = [a.replace("{include}", str(root / "include")).replace("{src}", str(tmp / "u.c")).replace("{obj}", str(tmp / "u.o"))
           for a in cfg.cmd] + ["-g"]
    subprocess.run(cmd, check=True, capture_output=True)
    dis = subprocess.run([OD, "-dl", str(tmp / "u.o")], capture_output=True, text=True).stdout
    at, cur = {}, None
    for l in dis.splitlines():
        m = re.search(r"u\.c:(\d+)\s*$", l)
        if m:
            cur = int(m.group(1)); continue
        m = re.match(r"\s*([0-9a-f]+):\t", l)
        if m and cur is not None:
            at.setdefault(int(m.group(1), 16), cur)
    return at


def lines(name, offsets):
    """Source line of the code at each offset (hex, from the function's start)."""
    at = line_map(name)
    for o in offsets:
        x = int(o, 16)
        before = max((a for a in at if a <= x), default=None)
        print(f"  +{x:#x}: " + (f"line {at[x]}" if x in at else f"inside line {at[before]} (code from +{before:#x})" if before is not None else "?"))


if __name__ == "__main__":
    if sys.argv[1] == "--lines":
        lines(sys.argv[2], sys.argv[3:])
    elif sys.argv[1] == "--explain":
        for n in sys.argv[2:]:
            print("==", n); explain(n)
    else:
        for n in sys.argv[1:]:
            try:
                print(fix(n))
            except Exception as e:
                print(f"{n}: failed ({type(e).__name__}: {e})")
