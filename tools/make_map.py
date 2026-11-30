#!/usr/bin/env python3
"""Rebuilds symbol_addrs.txt's overlay lines and build.json from splat.yaml, after the ROM map changes.

    cd source
    python3 tools/make_map.py        (needs baserom.z64; rewrites asm/, assets/, symbol_addrs.txt, build.json, objdiff.json)

The game has a main program and five overlays (its own table of them is at ROM 0x539A0). Overlays share addresses, so
two functions in different overlays can start at the same address. splat.yaml describes each overlay as a segment
with an `exclusive_ram_id`; this script then:

 1. runs splat with only main's names, to find where each overlay's functions start;
 2. writes a symbol_addrs.txt line for every overlay function, scoped with `rom:` and `segment:` (splat drops an
    overlay name that isn't scoped). Overlay 4's functions keep the plain name func_<address>; the other overlays'
    get `_ovl<N>` on the end, so that no two functions share a name. Lines that are not plain automatic names
    (a function someone renamed) are kept as they are;
 3. runs splat again with those names, and gives labels that two overlays both define a scoped name too (as
    `type:label`: without a type splat takes the address for the start of a function and cuts the function in two);
 4. writes build.json: the segments, every function (with its C file when src/<segment>/<name>.c exists, keeping
    the `own` data addresses already recorded), and the address of every name the code uses but no file defines.

Run `python3 build.py` afterwards: the map is right when it says "identical"."""
import json, re, shutil, subprocess, sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
ADDR = re.compile(r"/\*\s*([0-9A-F]+)\s+([0-9A-F]{8})\s+[0-9A-F]{8}\s*\*/")
FIRST = re.compile(r"/\*\s*([0-9A-F]+)\s+([0-9A-F]{8})\b")
BSS = re.compile(r"/\*\s*([0-9A-F]{8})\s*\*/\s*\.space")
DEFINES = re.compile(r"^\s*(?:glabel|dlabel|jlabel|alabel|ehlabel)\s+(\w+)|^\s*\.globl\s+(\w+)|^\s*(\w+):", re.M)
AUTO = re.compile(r"^(?:func|D|B|jtbl|L|RO|STR|FLT|DBL|bss|data|sub|gUnknown|unk|off|dword|word|byte|loc)_([0-9A-Fa-f]{1,8})$")
SCOPED = re.compile(r"^(\S+)\s*=\s*(0x[0-9A-Fa-f]+);\s*//.*\bsegment:(\w+)")
PLAIN_OVERLAY = "ovl4"  # the overlay whose functions keep unsuffixed names (most of the matched C is in it)


def splat() -> None:
    for d in ("asm", "assets", "build"):  # (build/ too: its objects are older splits of the same file names)
        shutil.rmtree(ROOT / d, ignore_errors=True)
    res = subprocess.run([sys.executable, "-m", "splat", "split", "splat.yaml"], cwd=ROOT, capture_output=True, text=True)
    if res.returncode:
        sys.exit("splat failed:\n" + (res.stdout + res.stderr)[-3000:])
    for generated in (ROOT / "src").glob("*.c"):
        generated.unlink()  # splat's INCLUDE_ASM files; this tree builds one object per function
    for ld in ROOT.glob("*.ld"):
        if not ld.name.startswith("splat-"):
            ld.replace(ROOT / f"splat-{ld.name}")


def overlays(config: dict) -> list[str]:
    return [s["name"] for s in config["segments"] if isinstance(s, dict) and s.get("exclusive_ram_id")]


def found_functions(seg: str) -> list[tuple[int, int, str]]:
    out = []
    for path in (ROOT / "asm" / "nonmatchings" / seg).glob("*.s"):
        m = ADDR.search(path.read_text(encoding="utf-8", errors="replace"))
        if m:
            out.append((int(m.group(2), 16), int(m.group(1), 16), path.stem))
    return sorted(out)


def write_symbols(config: dict) -> None:
    path = ROOT / "symbol_addrs.txt"
    ovl = overlays(config)
    kept, named = [], {}  # lines outside the overlays; (segment, address) -> a name someone chose
    for line in path.read_text(encoding="utf-8").splitlines():
        m = SCOPED.match(line)
        if m and m.group(3) in ovl:
            base = re.sub(r"_ovl\d+$", "", m.group(1))
            if not AUTO.match(base):
                named[(m.group(3), int(m.group(2), 16))] = line
            continue
        kept.append(line)
    path.write_text("\n".join(kept) + "\n", encoding="utf-8")
    splat()  # 1. the overlays' functions, as splat finds them
    lines = list(kept)
    for seg in ovl:
        suffix = "" if seg == PLAIN_OVERLAY else f"_{seg}"
        for vram, rom, _ in found_functions(seg):
            lines.append(named.pop((seg, vram), None)
                         or f"func_{vram:08X}{suffix} = 0x{vram:08X}; // type:func rom:0x{rom:X} segment:{seg}")
    lines += named.values()  # (labels inside functions, from step 3 of an earlier run)
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    splat()  # 2. with their names
    where: dict[str, list[tuple[str, int, int]]] = {}
    for seg in ovl:
        for p in (ROOT / "asm" / "nonmatchings" / seg).glob("*.s"):
            text = p.read_text(encoding="utf-8", errors="replace")
            for m in re.finditer(r"^\s*alabel\s+(\w+)\s*\n\s*/\*\s*([0-9A-F]+)\s+([0-9A-F]{8})", text, re.M):
                where.setdefault(m.group(1), []).append((seg, int(m.group(2), 16), int(m.group(3), 16)))
    twice = {n: w for n, w in where.items() if len(w) > 1}
    if twice:  # 3. a label two overlays both define
        for name, places in sorted(twice.items()):
            lines += [f"{name}_{seg} = 0x{vram:08X}; // type:label rom:0x{rom:X} segment:{seg}" for seg, rom, vram in places]
        path.write_text("\n".join(lines) + "\n", encoding="utf-8")
        splat()


def first_address(path: Path) -> tuple[int | None, int | None]:
    text = path.read_text(encoding="utf-8", errors="replace")
    if m := FIRST.search(text):
        return int(m.group(1), 16), int(m.group(2), 16)
    if m := BSS.search(text):
        return None, int(m.group(1), 16)
    return None, None


def write_build(config: dict) -> None:
    old = json.loads((ROOT / "build.json").read_text(encoding="utf-8"))
    own = {f["name"]: f["own"] for f in old["functions"] if f.get("own")}
    shared = {f["name"]: f["c"] for f in old["functions"] if f.get("c")}  # (a source can hold several functions)
    image = (ROOT / old["image"]).read_bytes()
    raw = [s for s in config["segments"]]
    starts = [s[0] if isinstance(s, list) else s["start"] for s in raw]
    segs = []
    for i, s in enumerate(raw):
        if isinstance(s, list):
            if len(s) == 1:
                continue
            s = {"start": s[0], "type": s[1], "name": s[2] if len(s) > 2 else f"{s[0]:X}"}
        segs.append(dict(s) | {"end": starts[i + 1] if i + 1 < len(starts) else len(image)})

    functions = []
    for path in (ROOT / "asm" / "nonmatchings").glob("*/*.s"):
        rom, vram = first_address(path)
        if vram is None:
            continue
        fn = {"name": path.stem, "seg": path.parent.name, "vram": vram, "rom": rom, "asm": path.relative_to(ROOT).as_posix()}
        c = f"src/{fn['seg']}/{fn['name']}.c"
        if not (ROOT / c).exists() and (ROOT / shared.get(fn["name"], c)).exists():
            c = shared[fn["name"]]
        if (ROOT / c).exists():
            fn |= {"c": c, "own": own.get(fn["name"], {})}
        functions.append(fn)
    functions.sort(key=lambda f: f["rom"])
    names = {f["name"] for f in functions}
    lost = sorted(p.as_posix() for p in (ROOT / "src").glob("*/*.c") if p.stem not in names)
    if lost:
        print("C files that no function in the new map uses:\n  " + "\n  ".join(lost))

    assembly, pieces = [], []
    for path in sorted((ROOT / "asm").glob("*.s")) + sorted((ROOT / "asm" / "data").glob("**/*.s")):
        rom, vram = first_address(path)
        obj = f"build/{path.relative_to(ROOT).with_suffix('.o').as_posix()}"
        assembly.append({"kind": "asm", "src": path.relative_to(ROOT).as_posix(), "obj": obj})
        pieces.append((path, vram, rom, obj))

    def blob(name: str, start: int, end: int) -> dict:
        path = ROOT / "assets" / f"{name}.bin"
        if not path.exists():
            path.parent.mkdir(exist_ok=True)
            path.write_bytes(image[start:end])
        assembly.append({"kind": "asm", "src": f"asm/bin/{name}.s", "obj": f"build/asm/bin/{name}.o"})
        return {"name": name, "kind": "raw", "start": start, "objects": [f"build/asm/bin/{name}.o"],
                "stub": f"asm/bin/{name}.s", "incbin": f"assets/{name}.bin"}

    layout = []
    for seg in segs:
        kind, start, end = seg.get("type"), seg["start"], seg["end"]
        name = re.sub(r"\W", "_", str(seg.get("name") or f"{start:X}"))
        if kind == "header":
            layout.append({"name": name, "kind": "raw", "start": start, "objects": [f"build/asm/{name}.o"]})
        elif kind == "bin":
            layout.append(blob(name, start, end))
        elif kind == "code":
            vram = int(seg["vram"])
            subs = [{"start": s[0], "type": s[1], "name": s[2] if len(s) > 2 else f"{s[0]:X}"} if isinstance(s, list) else s
                    for s in seg.get("subsegments", [])]
            subs = [s for s in subs if s.get("start") is not None]
            overlay = int(re.sub(r"\D", "", name)) if seg.get("exclusive_ram_id") else None
            tail = subs[-1] if subs and subs[-1]["type"] == "bin" else None  # an overlay's data, kept as the ROM has it
            code_end = tail["start"] if tail else end
            data = [{"vram": pv, "obj": obj} for path, pv, prom, obj in pieces if prom is not None and start <= prom < code_end]
            bss = [{"vram": pv, "obj": obj} for path, pv, prom, obj in pieces
                   if prom is None and pv is not None and vram <= pv and path.name.endswith(".bss.s") and overlay is None]
            bss_vram = next((int(s["vram"]) for s in seg.get("subsegments", [])
                             if isinstance(s, dict) and s.get("type") == "bss" and "vram" in s), None)
            entry = {"name": name, "kind": "code", "start": start, "end": code_end, "vram": vram, "bss_vram": bss_vram,
                     "bss_size": int(seg.get("bss_size") or 0) if not tail else 0,
                     "pieces": sorted(data, key=lambda d: d["vram"]), "bss": sorted(bss, key=lambda d: d["vram"])}
            if overlay:
                entry["overlay"] = overlay
            layout.append(entry)
            if tail:
                layout.append(blob(tail["name"], tail["start"], end)
                              | {"end": end, "vram": vram + tail["start"] - start, "overlay": overlay})

    defined = set(names)
    replaced = {f["asm"] for f in functions if "c" in f}  # (their assembly is not linked, so the labels in it are gone)
    for path in (ROOT / "asm").glob("**/*.s"):
        if path.relative_to(ROOT).as_posix() in replaced:
            continue
        defined.update(next(x for x in m.groups() if x)
                       for m in DEFINES.finditer(path.read_text(encoding="utf-8", errors="replace")))
    absolute: dict[str, int] = {}
    for auto in ("undefined_syms_auto.txt", "undefined_funcs_auto.txt"):
        for m in re.finditer(r"^\s*(\S+)\s*=\s*(0x[0-9A-Fa-f]+)\s*;", (ROOT / auto).read_text(encoding="utf-8"), re.M):
            if m.group(1) not in defined:
                absolute.setdefault(m.group(1), int(m.group(2), 16))
    for name, addr in old["symbols"].items():  # names given by hand earlier (not the automatic kind)
        if name not in defined and not AUTO.match(name) and not name.startswith(".L"):
            absolute.setdefault(name, addr)
    for line in (ROOT / "symbol_addrs.txt").read_text(encoding="utf-8").splitlines():
        if (m := SCOPED.match(line)) and "type:label" in line:  # (splat's label is local to one function's object)
            absolute[m.group(1)] = int(m.group(2), 16)
    for f in functions:  # automatic names that C uses and nothing defines: the address is in the name
        if "c" in f:
            for word in set(re.findall(r"\b[A-Za-z]\w*_[0-9A-Fa-f]{1,8}\b", (ROOT / f["c"]).read_text(encoding="utf-8"))):
                if (m := AUTO.match(word)) and word not in defined:
                    absolute.setdefault(word, int(m.group(1), 16))

    build = old | {"assembly": assembly, "segments": layout, "functions": functions,
                   "symbols": dict(sorted(absolute.items(), key=lambda kv: kv[1]))}
    (ROOT / "build.json").write_text(json.dumps(build, indent=1), encoding="utf-8")
    units = []
    for f in functions:
        unit = {"name": f"{f['seg']}/{f['name']}", "target_path": f"build/{Path(f['asm']).with_suffix('.o').as_posix()}",
                "metadata": {"complete": "c" in f, "source_path": f.get("c")}}
        if "c" in f:
            unit["base_path"] = f"build/{Path(f['c']).with_suffix('.o').as_posix()}"
        units.append(unit)
    (ROOT / "objdiff.json").write_text(json.dumps({"build_base": False, "build_target": False, "units": units}, indent=2),
                                       encoding="utf-8")
    c = sum(1 for f in functions if "c" in f)
    print(f"build.json: {len(layout)} segments, {len(functions)} functions ({c} with C), {len(absolute)} absolute names")


if __name__ == "__main__":
    config = yaml.safe_load((ROOT / "splat.yaml").read_text(encoding="utf-8"))
    write_symbols(config)
    write_build(config)
