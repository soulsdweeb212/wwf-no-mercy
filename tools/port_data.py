#!/usr/bin/env python3
"""Writes port/game_vars.tsv: every variable of the game that the PC's game files use and none of them defines, with its
size on both machines and how its bytes are turned from the N64's byte order. The PC port (Final Mutiny) turns the table
into C when it configures, and fills the variables from the player's ROM when it starts. The table holds names,
addresses, sizes and counts, and no value from the ROM.

Adapted from tools/port_data.py of the WCW/nWo Revenge decompilation (its port-groundwork branch, written for Turnbuckle
Dive). Revenge's port keeps most variables in blocks of memory at their N64 distances. Here each object is one variable
of its whole size, so this version works out the sizes, and it takes the widths from what the code does (below).

How it works:
1. tools/port_filelist.py names the files. clang prints each one's syntax tree, and tools/port_layouts.py, which this
   tool imports, follows every address through the whole program: for each read and write it knows the variables that it
   can reach, the offset and the width. The names that the files use and none defines are the variables.
2. Address and section: a name D_XXXXXXXX stands for its address, apart from those in MOVED. A name with an overlay's
   mark, D_XXXXXXXX_ovlN, stands for the same address in overlay N's memory: the PC's name for a variable where
   another overlay keeps one of its own (a collision, step16/pc_rules.md 3.9); it must lie in overlay N's data or BSS.
   In a memory configuration without overlay N it gets no row (that overlay's variable is not in that memory).
   No two names may stand for one address. build.json says where the main program's and each overlay's data lie,
   and the overlay table (OVERLAY_TABLE) where each overlay's zeroed memory ends; the tool checks the table's rows
   against build.json.
3. Size: the largest declaration of any file, and at least what the code reaches. Where a file declares an array without
   a size, or steps from a single value to the next, the object goes on to the next one, or to
   data that an address in the tables names. A use behind that stops the tool.
4. Widths, for data from the ROM: what the code reads decides, also through casts. An array that every file declares as
   bytes and that the code reads as 16-bit values holds 16-bit values. The declared types fill in what no code reads.
   Two reads of the same bytes at different widths stop the tool, unless LAYOUTS says what is right and why.
5. Addresses: an object of the ROM's data that holds addresses needs a description in tools/port_tables.py (its words:
   tools/port_shapes.py; data that only files beyond the developer match read is described in its BEYOND_MATCH_
   sections, which count for every set but "match"). Data that only such an address names gets a row of its own, rom_XXXXXXXX. The display lists
   there are walked command by command.
6. The checks: no two objects overlap, every object has an address and lies in one section, every address in a table
   leads to an object or a compiled function, and the widths of the descriptions agree with the code's reads.

The columns of the table are explained in docs/port.md, "The game's variables".

Usage, from source/ (Python 3.8 or later with only its standard library, clang, baserom.z64, and what build.py
extracts):
    python3 tools/port_data.py --jobs 2               writes port/game_vars.tsv
    python3 tools/port_data.py --jobs 2 --check       compares instead: exit status 1 when the file is out of date
    python3 tools/port_data.py --jobs 2 --verify      also looks at the values in the ROM and prints hints where one
                                                      looks wrong after turning (it never prints a value)
    python3 tools/port_data.py --jobs 2 --explain D_8014521C      what the tool knows about a variable
    python3 tools/port_data.py --jobs 2 --self-test   planted mistakes in a copy, each of which must be found
    python3 tools/port_data.py --jobs 2 --set boot --check     the same for the whole game from a natural boot (all five
                                                      overlays; port/game_vars_boot.tsv). Overlays that are never in
                                                      memory together put their data at the same addresses, so the
                                                      tool works out each memory configuration on its own and merges
                                                      their rows (run_configurations()). In memory that they share
                                                      (the main program's, overlay 1's) every configuration takes
                                                      the names, declarations and uses of all of them (Data.share())
    python3 tools/port_data.py --jobs 2 --set devboot --check     the same for the developer boot: the main program
                                                      with overlays 1, 2 and 4 (port/game_vars_devboot.tsv)
Other options: --output FILE, --tables FILE (another description file than tools/port_tables.py), --open (write the
table although some address tables have no description; their layout is "?").

Exit status: 0 the table is written, or up to date; 1 --check: out of date, or --self-test: a control failed, or a set
of several memory configurations ("boot") has problems, all printed; 2 the tool cannot write a right table and says
why.
"""
from __future__ import annotations

import argparse
import bisect
import importlib.util
import json
import math
import os
import re
import shutil
import struct
import sys
import tempfile
import time
import traceback
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

sys.dont_write_bytecode = True
sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_calls                                                                                      # noqa: E402
import port_layouts                                                                                    # noqa: E402
from port_calls import Failure, plural                                                                 # noqa: E402
from port_shapes import ANY, AUTO, F, GFX, P, RAW, VERTEX, VTX, ZERO, Address, Arr                   # noqa: E402

# ---- The port's choices ---------------------------------------------------------------------------------------------
# Three names stand on the PC for tables that the N64's code reaches from an address before them (docs/port.md, "Names
# inside other objects"). D_8014FD38 (wave C2-data): func_8012F344_ovl3 indexes it by the kind of match, 0x10 to 0x15;
# its six addresses start 0x40 bytes after the name, where the ROM's data before them is the lists they point to.
MOVED = {"D_80143CE6": 0x80144670, "D_80143D32": 0x801446BC, "D_8014FD38": 0x8014FD78}

# What the port defines by hand, with its size in bytes on the N64 and on the PC.
PORT_DEFINES = {
    "D_80000300": (4, 4),                # the N64's TV type, which its boot code writes
    "D_8000030C": (4, 4),                # the N64's reset type (libultra's osResetType): 0 after power on, 1 after
                                         # the reset button; the port always starts as after power on
    "D_800BD960": (0x1C000, 0x1C000),    # the memory that func_80003420 gives to the music library
    "D_8038F800": (0x38400, 0x38400),    # the two frame buffers: 480 x 240 pixels of 2 bytes
    "D_803C7C00": (0x38400, 0x38400),
    "D_8016B920_ovl3": (8, 8),           # overlay 3's four u16 at 0x8016B920, past its memory, where the N64 finds
                                         # what overlay 4 left there (port_decls.h); the port keeps four zeros
                                         # (decided 2026-12-22: as wave C1 made it, for now)
}

# Names in the port's choices (PORT_DEFINES, SIZES, LAYOUTS, MOVED, NARROW) that only files beyond the developer match
# use, so the set "match" does not count them as unused: D_8000030C (overlay 2's func_80106944_ovl2 reads it),
# D_8012E560 (overlay 2's func_8011209C_ovl2 draws it), D_8014FD38 and D_8016B920_ovl3 (overlay 3's func_8012F344_ovl3
# and func_8010A19C_ovl3), D_80147454 and D_80147464 (overlay 5's func_8011CB7C_ovl5 and func_80141034_ovl5).
CHOICES_BEYOND_MATCH = frozenset({"D_8000030C", "D_8012E560", "D_8014FD38", "D_8016B920_ovl3", "D_80147454",
                                  "D_80147464"})

# Variables of the main program's code that lie in the overlays' zeroed memory, where whichever overlay is loaded has
# its BSS, so that each memory configuration puts them in another overlay's BSS. The port keeps one variable for each
# and clears it whenever it loads an overlay, as the N64 zeroes an overlay's BSS (step 16, decided 2026-12-19): name ->
# (the overlay whose variable it is, the reason). Its row gets the section "overlays.bss" (merge_rows()). In a memory
# configuration without that overlay it is no part of the loaded overlay's memory: it ends no object there and
# overlaps none (0x801594D8 lies inside overlay 2's picture cache D_80152750; on the N64 func_800140B4 then reads a
# byte of that cache, inferred, and on the PC the port's variable).
OVERLAYS_BSS: dict = {
    "D_801594D8": (4, "the match's variable in overlay 4's BSS, which func_800140B4 (main; overlay 1 calls it) reads in "
                      "every frame, also while overlay 2 is loaded"),
}

# Sizes that neither the declarations nor the next object give: name -> (bytes on the N64, the reason).
SIZES: dict = {
    "D_80054A30": (0x50, "func_80001340 copies 0x50 bytes from it, as from the two video modes before it; the SDK's "
                         "own data follows, which the port does not have"),
}

# Data whose widths the code's reads and the declarations do not settle: name -> (the parts in order, the reason). A
# part is (count, shape); the parts must fill the object, and what the code reads must still fit them.
VIDEO_MODE = ([(20, 4)], "func_80001340 only copies it into D_80060B40, which it uses as 20 values of 4 bytes")
LAYOUTS: dict = {
    "D_80054990": VIDEO_MODE,
    "D_800549E0": VIDEO_MODE,
    "D_80054A30": VIDEO_MODE,
    "D_80048350": ([(0x3E, 1), (0x2D, 2)],
                   "func_80017780 reads its first 0x3E bytes one by one; func_800173C0 reads 16-bit values from +0x3E "
                   "on, which the N64 code names from an address before the table"),
    "D_80145E58": ([(0x18, 1), (12, 4)],
                   "func_80101BDC reads rows of three bytes, eight of them; func_80101D4C passes rows of three floats "
                   "from +0x18 on, which the N64 code names from an address before the table"),
    "D_80146264": ([(2, [2, 4]), (5, 4)],
                   "func_801128C8 reads two rows of a 16-bit number and a float, and then five floats, which the N64 "
                   "code names from an address inside the second row"),
    "D_8012E560": ([(0x60, VERTEX)],
                   "overlay 2's 96 vertices of the opening's two walls of names: func_8011209C_ovl2 only hands their "
                   "address to G_VTX commands, so no C code reads them and the declaration says bytes; the RSP reads "
                   "16-bit coordinates (step 16, the boot's diagnosis s4)"),
    "D_80144C1C": ([(4, 1), (4, 2)],
                   "func_800DC52C and func_800DC5A8 read its first three bytes; func_800E01A4 reads 16-bit values from "
                   "+4 on, whose smallest index is 1"),
}

# Reads of a value's single bytes or of two values at once that are right on the PC as they are written, so they do not
# decide the width: (name, file) -> the reason.
NARROW: dict = {
    ("D_80147454", "src/ovl5/func_80141034_ovl5.c"): (
        "func_8011CB7C_ovl5 passes it (eight 16-bit colours, as it declares it) only to operation 0x1E of "
        "func_80141034_ovl5, which reads 16-bit colours; the 4-byte read is operation 0xE's move record, which the "
        "tool reaches through the same parameter (wave D1, group D's request)"),
    ("D_80147464", "src/ovl5/func_80141034_ovl5.c"): (
        "as D_80147454: func_8011CB7C_ovl5 passes it only to operation 0x1E, which reads 16-bit colours (wave D1, "
        "group D's request)"),
}

# The overlay table: five rows of nine numbers, which func_80026888 hands to the function that loads an overlay. They
# are the N64's addresses, and stay numbers on the PC. Row N - 1 is overlay N's: where it starts and ends in the ROM,
# its load address, and where its code, its data and its zeroed memory (BSS) start and end. The tool takes the end of
# each overlay's BSS from it (build.json does not have it), and checks the rest against build.json.
OVERLAY_TABLE = (0x80052DA0, 0x80052E54)
# ---- end of the port's choices --------------------------------------------------------------------------------------

BE_READS = {"port_be16": 2, "port_be32": 4, "port_be64": 8, "port_write_be16": 2, "port_write_be32": 4}
# A name that spells out its address: D_80150640, or with an overlay's mark D_80150640_ovl2. The mark is the PC's name
# for one overlay's variable where another overlay, never in memory together with it, keeps a variable of its own at
# the same address (a collision; step16/pc_rules.md 3.9): the file says `#define D_80150640 D_80150640_ovl2` for the
# PC. Group 1 is the address, group 2 the overlay of the mark (None without one).
_NAME = re.compile(r"D_(8[0-9A-F]{7})(?:_ovl([1-5]))?$")
HEADER = """\
# Written by tools/port_data.py; do not edit. docs/port.md, "The game's variables", explains the columns.
"""


# ---------------------------------------------------------------------------------------------------------------------
# Reading the files: port_layouts' reader, which also keeps the declared types and the arguments of a few functions
# ---------------------------------------------------------------------------------------------------------------------
def declared(types: port_layouts.Types, t: tuple) -> tuple:
    """A type without its file: ("a", count, element), ("r", size, alignment, ((offset, type), ...), name), ("i",
    bytes), ("d", bytes), ("p",), or ("?",)."""
    if t[0] == "a":
        return "a", t[1], declared(types, t[2])
    if t[0] == "r":
        laid = types.layout(t[1])
        if not laid:
            return ("?",)
        bits = any(f[3] is not None for f in types.records[t[1]][2])
        fields = tuple((laid[2][f[0]][0], declared(types, laid[2][f[0]][1])) for f in types.records[t[1]][2]
                       if f[0] in laid[2])
        return "r", laid[0], laid[1], fields, types.called.get(t[1]) or "", bits
    return (t[0],) if t[0] in ("p", "f") else t


class Reader(port_layouts.Reader):
    def __init__(self, *args):
        super().__init__(*args)
        self.out["declared"] = {}         # name -> [(the PC's type, with the N64's addresses, its text, in a header)]
        self.out["be"] = []               # (node, width): addresses given to READ_BE16 and its like
        self.out["dl"] = []               # (node, line): addresses given to DL_ADDR
        self.out["copies"] = []           # (node, type, line, steps): structs that the code reads as a whole
        self.out["defines"] = set()       # variables that the file defines
        self.pointers: set = set()        # local variables that hold an address

    def site(self, address, name: str, width: int, kind: str, rw: str, value=None) -> None:
        super().site(address, name, width, kind, rw, value)
        if address.node is not None:
            self.out["sites"][-1].append(self.stride_of(address.steps))

    def stride_of(self, steps: dict) -> int:
        """How far it is from one row to the next, where the code steps by an index: 0 if it does not, or if only a
        pointer that a local variable holds is stepped."""
        rows = [abs(per) for v, per in steps.items() if per and v not in self.pointers]
        return math.gcd(*rows) if rows else 0

    def read(self, e: dict):
        if self.type(e)[0] == "p" and port_layouts.bare(e).get("kind") == "DeclRefExpr":
            self.pointers.add(self.is_local(e))
        return super().read(e)

    def cast(self, e: dict, x: dict):
        v = super().cast(e, x)
        if e.get("castKind") == "LValueToRValue" and v.node is not None:
            t = self.type(e)
            if t[0] == "r":
                self.out["copies"].append((v.node, declared(self.flat, t), self.line, self.stride_of(v.steps)))
        return v

    def extern(self, d: dict) -> None:
        super().extern(d)
        t = self.type(d)
        q = d.get("type") or {}
        header = "includedFrom" in ((d.get("loc") or {}).get("expansionLoc") or d.get("loc") or {})
        self.out["declared"].setdefault(d.get("name"), []).append(
            (declared(self.types, t), declared(self.flat, t), q.get("qualType", ""), header))

    def call(self, e: dict, inner: list):
        callee = port_layouts.bare(inner[0])
        name = (callee.get("referencedDecl") or {}).get("name")
        before = len(self.out["calls"])
        v = super().call(e, inner)
        if name in BE_READS and len(self.out["calls"]) > before:
            node = self.out["calls"][before][1][0] if self.out["calls"][before][1] else None
            if node is not None:
                self.out["be"].append((node, BE_READS[name], self.line))
        elif name == "port_dl_addr" and v.node is not None:
            self.out["dl"].append((v.node, self.line))
        return v

    def run(self, tree: dict) -> dict:
        for node in port_layouts.children(tree):
            if node.get("kind") == "VarDecl" and node.get("storageClass") not in ("extern", "static"):
                self.out["defines"].add(node.get("name"))
        return super().run(tree)


class Memory(port_layouts.Memory):
    def at(self, address: int, place: bool = False) -> tuple | None:
        """As port_layouts counts, but data that only the ROM's tables name is an object of its own, and no place behind
        the variable before it."""
        hit = super().at(address, place)
        return (("g", f"the data at 0x{address:08X}"), 0) if hit and not place and hit[0][0] == "g" and hit[1] else hit


def read_file(job: tuple) -> list:
    port_layouts.Reader = Reader          # (each worker process has its own copy of the module)
    return port_layouts.read_file(job)


def read_files(clang: str, root: Path, files: list, jobs: int) -> list:
    job = [(clang, str(root), f) for f in files]
    if len(files) < 4:
        return [x for j in job for x in read_file(j)]
    with ProcessPoolExecutor(max_workers=max(1, jobs)) as pool:
        return [x for pair in pool.map(read_file, job, chunksize=8) for x in pair]


# ---------------------------------------------------------------------------------------------------------------------
# Types and layouts
# ---------------------------------------------------------------------------------------------------------------------
def size_of(t: tuple, word: int) -> int | None:
    """The size of a declared type; None for an array without a size or a struct without a definition."""
    if t[0] == "a":
        e = size_of(t[2], word)
        return None if t[1] is None or e is None else t[1] * e
    return {"r": lambda: t[1], "i": lambda: t[1], "d": lambda: t[1], "p": lambda: word}.get(t[0], lambda: None)()


def scalars(t: tuple, word: int, at: int = 0, limit: int = 1 << 16) -> list:
    """[(offset, width, kind)] of a type's values; kind is "i", "d" or "p"."""
    if t[0] == "a":
        step = size_of(t[2], word) or 0
        out = []
        for i in range(min(t[1] or 0, limit)):
            out += scalars(t[2], word, at + i * step, limit)
        return out
    if t[0] == "r":
        # The members of a union lie over the same bytes: a value that two of them give alike counts once (Ovl5Page's
        # unk0 and cursor), else the table's layout would list it twice and final-mutiny's game_vars.py refuses it.
        out, seen = [], set()
        for offset, f in t[3]:
            for x in scalars(f, word, at + offset, limit):
                if x not in seen:
                    seen.add(x)
                    out.append(x)
        return out
    return [(at, word if t[0] == "p" else t[1], t[0])] if t[0] in "pid" else []


def align_of(t: tuple, word: int) -> int:
    if t[0] == "a":
        return align_of(t[2], word)
    return t[2] if t[0] == "r" else word if t[0] == "p" else t[1] if t[0] in "id" else 1


def base(t: tuple) -> tuple:
    while t[0] == "a":
        t = t[2]
    return t


def wider(view: tuple) -> bool:
    """Whether one element of a declared type (the PC's, the N64's) has another size on the PC."""
    return size_of(base(view[0]), 8) != size_of(base(view[1]), 4)


class Laid:
    """A shape on both machines: the size and alignment of one, and its fields (N64 offset, PC offset, code, target)."""

    def __init__(self, shape):
        self.fields = []
        if isinstance(shape, int):
            if shape not in (1, 2, 4, 8):
                raise Failure(f"a value of {shape} bytes")
            self.n64 = self.pc = self.n64_align = self.pc_align = shape
            self.fields = [(0, 0, str(shape), None)]
        elif isinstance(shape, Address):
            self.n64 = self.n64_align = 4
            self.pc = self.pc_align = shape.pc
            self.fields = [(0, 0, shape.code, shape.target)]
        elif shape == F:
            self.n64 = self.n64_align = 4
            self.pc = self.pc_align = 8
            self.fields = [(0, 0, "f", None)]
        elif isinstance(shape, Arr):
            if not isinstance(shape.count, int):
                raise Failure(f"{shape!r} inside a record: an array there needs a number")
            e = Laid(shape.elem)
            self.n64, self.pc = e.n64 * shape.count, e.pc * shape.count
            self.n64_align, self.pc_align = e.n64_align, e.pc_align
            self.fields = [(a + k * e.n64, b + k * e.pc, c, t) for k in range(shape.count) for a, b, c, t in e.fields]
        elif isinstance(shape, (list, tuple)):
            a = b = 0
            self.n64_align = self.pc_align = 1
            for s in shape:
                e = Laid(s)
                a = (a + e.n64_align - 1) // e.n64_align * e.n64_align
                b = (b + e.pc_align - 1) // e.pc_align * e.pc_align
                self.fields += [(a + x, b + y, c, t) for x, y, c, t in e.fields]
                a, b = a + e.n64, b + e.pc
                self.n64_align, self.pc_align = max(self.n64_align, e.n64_align), max(self.pc_align, e.pc_align)
            self.n64 = (a + self.n64_align - 1) // self.n64_align * self.n64_align
            self.pc = (b + self.pc_align - 1) // self.pc_align * self.pc_align
        else:
            raise Failure(f"{shape!r} cannot be a part of a record or an array")


def part(count: int, n64: int, pc: int, fields) -> str:
    return f"{count:x}:{n64:x}:{pc:x}:" + ",".join(f"{a:x}.{b:x}.{c}" for a, b, c in fields)


def parts(codes: list) -> str:
    """The layout of an object that has the same bytes on both machines, from the code of each of its bytes: (offset of
    the value, its code). Repeated rows become one part."""
    starts = [(i, c[1]) for i, c in enumerate(codes) if c[0] == i]
    if len({c for _, c in starts}) == 1:
        w = int(starts[0][1])
        return part(len(starts), w, w, [(0, 0, starts[0][1])])
    at = {i: k for k, (i, _) in enumerate(starts)}
    at[len(codes)] = len(starts)
    out, i = [], 0
    while i < len(codes):
        best = None
        for row in [p for p in range(1, min(len(codes) - i, 0x200) + 1) if i + p in at]:
            first, n = starts[at[i]:at[i + row]], 1
            while i + (n + 1) * row in at:
                k = at[i + n * row]
                if k + len(first) != at[i + (n + 1) * row] or any(
                        starts[k + j] != (a + n * row, c) for j, (a, c) in enumerate(first)):
                    break
                n += 1
            cost = (len(first) + 2) / (n * row)
            if best is None or cost < best[0] - 1e-9:
                best = (cost, row, n, first)
        _, row, n, first = best
        out.append(part(n, row, row, [(a - i, a - i, c) for a, c in first]))
        i += row * n
    return ";".join(out)


# ---------------------------------------------------------------------------------------------------------------------
# The ROM and its sections
# ---------------------------------------------------------------------------------------------------------------------
class Rom:
    def __init__(self, root: Path, build: dict, overlays: tuple = (4,)):
        """The sections of the main program and of `overlays` (the set's, or those of one memory configuration):
        each overlay's data from build.json's raw segment, and its BSS from its row of the overlay table."""
        path = root / "baserom.z64"
        if not path.is_file():
            raise Failure(f"{path}: not found. This tool reads the addresses in the ROM's data tables")
        self.bytes = path.read_bytes()
        main = next(s for s in build["segments"] if s["name"] == "main")
        data = main["pieces"][0]["vram"]
        end = main["vram"] + main["end"] - main["start"]
        # name, first address, end, the ROM offset of the first byte (None: zeroed)
        self.sections = [("main.data", data, end, main["start"] + data - main["vram"]),
                         ("main.bss", main["bss_vram"], main["bss_vram"] + main["bss_size"], None)]
        for ov in overlays:
            code = [s for s in build["segments"] if s.get("overlay") == ov and s["kind"] == "code"]
            over = [s for s in build["segments"] if s.get("overlay") == ov and s.get("incbin") and "vram" in s]
            if len(code) != 1 or len(over) != 1:
                raise Failure(f"build.json: overlay {ov} has not one code segment and one data segment")
            code, over = code[0], over[0]
            bss = over["vram"] + over["end"] - over["start"]
            row = [self.word(OVERLAY_TABLE[0] + 36 * (ov - 1) + 4 * k) for k in range(9)]
            want = [code["start"], over["end"], code["vram"], code["vram"], over["vram"], over["vram"], bss, bss]
            if row[:8] != want or row[8] < bss:
                raise Failure(f"the overlay table's row for overlay {ov} (0x{OVERLAY_TABLE[0] + 36 * (ov - 1):08X}) "
                              "does not agree with build.json's segments of the overlay")
            self.sections += [(f"ovl{ov}.data", over["vram"], bss, over["start"]),
                              (f"ovl{ov}.bss", bss, row[8], None)]

    def section(self, a: int) -> tuple | None:
        return next((s for s in self.sections if s[1] <= a < s[2]), None)

    def filled(self, a: int) -> bool:
        s = self.section(a)
        return s is not None and s[3] is not None

    def read(self, a: int, size: int) -> bytes:
        s = self.section(a)
        if s is None or s[3] is None or a + size > s[2]:
            raise Failure(f"0x{a:08X}: not in data that the ROM fills")
        return self.bytes[s[3] + a - s[1]:s[3] + a - s[1] + size]

    def word(self, a: int) -> int:
        return int.from_bytes(self.read(a, 4), "big")


# The overlays whose data gets the overlay's mark in the names this tool makes for data that no C file names.
# Overlays 2, 3, 4 and 5 are loaded at the same address (never together), so the same address can be data of each:
# rom_8014BEC8 is a list in overlay 4's data and another in overlay 3's. The names of overlays 2 and 4 came first (the
# match's and the developer boot's tables use them) and stay plain; overlays 3 and 5 take the mark, as their variables
# do in a collision (tools/port_filelist.py reports those).
MARKED_ROM_NAMES = ("ovl3", "ovl5")


def rom_name(address: int, section: tuple | None) -> str:
    """The name of data that no C file names: rom_ and its address, and in overlay 3's or 5's data the overlay's mark
    (rom_8014BEC8_ovl3)."""
    name = f"rom_{address:08X}"
    overlay = section[0].split(".")[0] if section else ""
    if overlay in MARKED_ROM_NAMES:
        name += f"_{overlay}"
    return name


class Object:
    """One row of the table."""

    def __init__(self, name: str, address: int, size: int, why: str):
        self.name, self.address, self.size, self.why = name, address, size, why
        self.pc_size, self.kind, self.layout, self.pc_type, self.section = size, "", "-", "-", ""
        self.align = 1
        self.shape = None                 # of an object that tools/port_tables.py describes
        self.codes = None                 # of an object of values: (offset of the value, its code) for each byte
        self.notes: list = []

    @property
    def end(self) -> int:
        return self.address + self.size

    def row(self) -> str:
        # (the same alignment as on the N64, up to 8: a file can read values through an array of bytes)
        natural = min(8, self.address & -self.address, self.pc_size & -self.pc_size)
        align = 16 if self.pc_size >= 16 else max(self.align, natural)
        return "\t".join([self.name, f"{self.address:08X}", self.section, f"{self.size:x}", f"{self.pc_size:x}",
                          f"{align:x}", self.kind, self.layout, self.pc_type])


class Use:
    """One read or write of memory, at an offset from a variable's address."""
    __slots__ = ("base", "offset", "width", "kind", "rw", "moved", "steps", "file", "line", "sure", "row")

    def __init__(self, *values):
        for slot, v in zip(self.__slots__, values):
            setattr(self, slot, v)

    def where(self) -> str:
        return f"{self.file}:{self.line}"


# ---------------------------------------------------------------------------------------------------------------------
# The variables
# ---------------------------------------------------------------------------------------------------------------------
class Data:
    def __init__(self, root: Path, facts: list, decomp, tables, open_tables: bool = False, part: bool = False):
        """The work comes in two halves. The first (here) reads what the files say: the names (stage 1), what the code
        does with each variable, and the declarations (stage 2). The second (finish()) works out the rows from that:
        sizes, the descriptions of tools/port_tables.py, widths, and the checks (stages 3 to 6).

        part: the files of one memory configuration of a program with several (run_configurations()). The choices
        that name a variable that none of these files uses are then checked over all the configurations instead, and
        the second half waits: run_configurations() first adds, with share(), what the other configurations' files
        say about the memory they share with this one, and then calls finish()."""
        self.root, self.decomp, self.tables, self.open_tables = root, decomp, tables, open_tables
        self.part = part
        self.rom = Rom(root, decomp.build, decomp.overlays)
        self.problems: list = []          # everything that stops the tool, all of it at once
        self.hints: list = []
        self.pc = {f["file"]: f for f in facts if f["pc"]}
        self.n64 = {f["file"]: f for f in facts if not f["pc"]}
        self.files = dict(self.pc)        # file -> facts of every file whose uses this object holds (share() adds)
        self.shared_starts: set = set()   # where variables of other configurations start, in memory shared with them
        self.shared_names: dict = {}      # address -> the name that another configuration's files give it there
        self._names()
        self._solve(facts)
        self._declarations()
        if not part:
            self.finish()

    def share(self, others: list) -> None:
        """Takes in what the other memory configurations of the program know about the memory that this one shares
        with them (others: a SharedFacts for each other configuration). That is the main program's memory, which is
        always loaded, and overlay 1's while overlay 2, 3 or 5 is loaded beside it (step 16, review finding F4).

        The memory is the same in every configuration, so each configuration must give its variables there the same
        rows. Within one configuration a variable is as large as the largest declaration of any file, at least as far
        as any use reaches, and ends at the next name that a file uses; its widths come from all its reads. share()
        makes that the rule over all the configurations: it adds the other configurations' names (each the start of
        a variable here too), declarations and uses at addresses in shared memory, and data there that only this
        configuration's tables reach keeps the other configurations' name for it (shared_names), not a rom_ name of
        its own. Rows that still differ afterwards are real conflicts, which merge_rows() reports. Call it before
        finish()."""
        for other in others:
            for address in other.starts:
                if other.shares_memory(self.rom, address):
                    self.shared_starts.add(address)
            for name, address in other.names.items():
                if other.shares_memory(self.rom, address):
                    self.shared_names.setdefault(address, name)
            for name, found in other.types.items():
                address = other.names.get(name)
                if address is None or not other.shares_memory(self.rom, address):
                    continue
                for declaration in found:
                    if declaration not in self.types[name]:
                        self.types[name].append(declaration)
            for address, uses in other.uses.items():
                if other.shares_memory(self.rom, address):
                    self.uses[address] += [u for u in uses if u.file not in self.pc]
            for address, sizes in other.steps.items():
                if other.shares_memory(self.rom, address):
                    for size, places in sizes.items():
                        self.steps[address][size] |= places
            for address, reads in other.big_endian.items():
                if other.shares_memory(self.rom, address):
                    self.big_endian[address] += [r for r in reads if r not in self.big_endian[address]]
            for address, places in other.drawn.items():
                if other.shares_memory(self.rom, address):
                    self.drawn[address] |= places
            for address, functions in other.outside.items():
                if other.shares_memory(self.rom, address):
                    self.outside[address] |= functions
            for file, facts in other.files.items():
                self.files.setdefault(file, facts)

    def finish(self) -> None:
        """The second half of the work (stages 3 to 6): the rows and the checks."""
        self.claims: dict = {}            # address -> [shape of one, how many, where it is named]
        before = list(self.problems)
        for _ in range(2):                # the first round finds the addresses in the tables, where objects can end
            self.problems = list(before)
            self._labels()
            self._sizes()
            self._tables()
        self._values()
        self._zero()
        self._others()
        self._check()

    def problem(self, text: str) -> None:
        if text not in self.problems:
            self.problems.append(text)

    # -- 1. The names
    def _names(self) -> None:
        self.defined = set().union(*(f["defines"] for f in self.pc.values()))
        used = set().union(*(f["uses"] for f in self.pc.values()))
        rom_name = port_layouts._ROM_NAME
        symbols = self.decomp.symbols
        area = f"overlay {self.decomp.overlays[0]}"         # (a function's name declared as a variable is none)
        self.used = {n for n in used - self.defined
                     if not rom_name.match(n) and not self.decomp.functions_named(n, area)
                     and not (n.startswith("func_") and self.rom.section(symbols.get(n, 0)) is None)}
        self.address: dict = {}
        self.elsewhere: set = set()       # marked names of overlays this configuration does not have (no rows)
        for n in sorted(self.used):
            m = _NAME.match(n)
            a = MOVED.get(n) or symbols.get(n) or (int(m.group(1), 16) if m else None)
            if m and m.group(2) and int(m.group(2)) not in self.decomp.overlays:
                # A marked name of an overlay that this memory configuration does not have: that overlay's variable,
                # which is not in this memory (overlay 1's code names overlay 3's D_801581C0_ovl3 on a path that runs
                # only beside overlay 3). It gets no row here; a program without that overlay gives its code a
                # stand-in (step 16, B-port).
                self.elsewhere.add(n)
                continue
            if n in PORT_DEFINES:
                a = int(n[2:10], 16)       # (the address's digits, also of a name with an overlay's mark)
            elif a is None or self.rom.section(a) is None:
                self.problem(f"{n}: no address in the game's data. {self._users(n)}")
                continue
            elif m and n not in MOVED and a != int(m.group(1), 16):
                self.problem(f"{n}: build.json puts it at 0x{a:08X}")
            elif m and m.group(2):
                mark_overlay = m.group(2)
                section_name = self.rom.section(a)[0]
                if not section_name.startswith(f"ovl{mark_overlay}."):
                    self.problem(f"{n}: its mark names overlay {mark_overlay}, and 0x{a:08X} lies in {section_name}. "
                                 f"{self._users(n)}")
            self.address[n] = a
        # One variable has one name: a marked name and the plain one (or two other names) for the same address in one
        # memory configuration would be two rows of the table for the same memory.
        names_at = defaultdict(list)
        for n, a in self.address.items():
            names_at[a].append(n)
        for a, names in sorted(names_at.items()):
            if len(names) > 1:
                self.problem(f"{' and '.join(sorted(names))} name the same address 0x{a:08X}: one variable must have "
                             "one name")

    def _users(self, name: str) -> str:
        files = sorted(f for f, x in self.pc.items() if name in x["uses"])
        return f"Used by {', '.join(files[:3])}" + (f" and {len(files) - 3} more" if len(files) > 3 else "")

    # -- What the code does with each variable
    def _solve(self, facts: list) -> None:
        used = set().union(*(f["uses"] for f in facts))
        memory = Memory(self.decomp, used)
        for f in self.n64.values():
            for name, e in f["externs"].items():
                m = _NAME.match(name)
                if m and e[0]:
                    a = int(m.group(1), 16)
                    memory.extent[a] = max(memory.extent.get(a, 0), e[0])
        self.memory = memory
        self.pointed = {w for a, w in memory.words.items() if not OVERLAY_TABLE[0] <= a < OVERLAY_TABLE[1]
                        and self.rom.filled(a) and self.rom.section(w) is not None and not self._code(w)}
        self.function_tables = [self.address[n] for n, s in self.tables.TABLES.items()
                                if n in self.address and isinstance(s, Arr) and s.elem == F]
        program = port_layouts.Program(list(self.pc.values()), memory, self.decomp, True)
        self.uses = defaultdict(list)     # address of the variable or label it starts from -> its uses
        self.steps = defaultdict(lambda: defaultdict(set))       # the same -> a row's size -> the files that step so
        self.big_endian = defaultdict(list)                      # the same -> (offset, width, place in the code)
        self.drawn = defaultdict(set)     # the same -> places in the code that give it to DL_ADDR
        self.outside = defaultdict(set)   # the same -> functions outside the set that get it

        def places(node: int, start: int) -> list:
            """The variables and the data without a name that a node can point into."""
            return [(a, o) for a, o in ((self._base(p[0]), p[1]) for p in program.points[node + start]) if a]

        for file, f in self.pc.items():
            b = program.base[file]
            for s in f["sites"]:
                node, line, _, width, kind, rw, _, _, _, moved, _, steps = s[:12]
                row = s[-1]                   # what Reader.site adds
                found = places(node, b)
                many = Counter(a for a, _ in found)
                for a, offset in found:
                    sure = len(many) == 1 and many[a] <= 12 and len(program.points[node + b]) == len(found)
                    self.uses[a].append(Use(a, offset, width, kind, rw, moved, steps, file, line, sure, row))
            for node, t, line, row in f["copies"]:       # (a byte in the struct can be padding: it proves nothing)
                found = places(node, b)
                for a, offset in found:
                    sure = len(found) == 1 and len(program.points[node + b]) == 1
                    self.uses[a] += [Use(a, offset + x, w, k, "r", 0, bool(row), file, line, sure, row)
                                     for x, w, k in scalars(t, 4) if w > 1]
            for node, line, _, size in f["rows"]:
                for a, _ in places(node, b):
                    self.steps[a][size].add(f"{file}:{line}")
            for node, width, line in [*f["be"], *((x[0], x[3], x[1]) for x in f.get("big", ()))]:
                for a, offset in places(node, b):
                    self.big_endian[a].append((offset, width, f"{file}:{line}"))
            for node, line in f["dl"]:
                for a, _ in places(node, b):
                    self.drawn[a].add(f"{file}:{line}")
            for name, args, _ in f["calls"]:
                if name not in BE_READS and program.find(name, file) is None:
                    for node in args:
                        for a, _ in places(node, b) if node is not None else ():
                            self.outside[a].add(name)

    def _base(self, obj: tuple) -> int | None:
        """The address of a solver's object that is a variable or a label of the game's data."""
        if obj[0] != "g":
            return None
        m = _NAME.match(obj[1])
        if m:
            return MOVED.get(obj[1]) or int(m.group(1), 16)
        m = re.match(r"the data at 0x([0-9A-F]{8})$", obj[1])
        return int(m.group(1), 16) if m else None

    def _declarations(self) -> None:
        """name -> [(PC type, N64 type, text, file)]: the declarations of the files that use it."""
        self.types = defaultdict(list)
        self.header: dict = {}
        for file, f in self.pc.items():
            for name, found in f["declared"].items():
                for pc, n64, text, header in found:
                    if header:
                        self.header[name] = (pc, n64, text)
                    elif name in f["uses"]:
                        self.types[name].append((pc, n64, text, file))
        for name, (pc, n64, text) in self.header.items():
            self.types[name].append((pc, n64, text, "include/port_decls.h"))

    # -- 3. Sizes
    def _labels(self) -> None:
        """Where an object of the ROM's data can end, beside the next variable: at data that an address in the tables
        names, and at a switch's jump table (three or more addresses inside the code in a row), which the PC does not
        read. A name that only other files use is no end: it can name a place inside the object."""
        self.ends = set(self.claims)
        spans = [(0x80000400, self.rom.sections[0][1])] + [self.decomp.code[ov] for ov in self.decomp.overlays]
        for _, lo, hi, offset in self.rom.sections:
            run = 0
            for a in range(lo, hi, 4) if offset is not None else ():
                w = self.rom.word(a)
                run = run + 1 if w % 4 == 0 and any(x <= w < y for x, y in spans) else 0
                if run == 3 and not any(d <= a < d + 0x400 for d in self.function_tables):
                    self.ends.add(a - 8)
        defined_at = {int(m.group(1), 16) for m in map(_NAME.match, self.defined) if m}
        outside = {self.address[n] for n in self.outside_overlays()}
        self.starts = sorted((set(self.address.values()) | defined_at | self.shared_starts) - outside)

    def outside_overlays(self) -> set:
        """The names of OVERLAYS_BSS that this configuration uses without the overlay they belong to: port variables
        outside the loaded overlay's memory here."""
        return {n for n, (owner, _) in OVERLAYS_BSS.items() if n in self.address and owner not in self.decomp.overlays}

    def _code(self, a: int) -> bool:
        return bool(self.decomp.functions_at(a, f"overlay {self.decomp.overlays[0]}"))

    def _limit(self, a: int) -> int:
        """The next variable of the program, or the section's end."""
        end = self.rom.section(a)[2]
        i = bisect.bisect_right(self.starts, a)
        return min(end, self.starts[i]) if i < len(self.starts) else end

    def _sizes(self) -> None:
        self.objects: dict = {}
        for name, a in self.address.items():
            if name in PORT_DEFINES:
                continue
            o = Object(name, a, 0, "")
            o.section = self.rom.section(a)[0]
            self.objects[a] = o
            limit = self._limit(a)
            sizes = {size_of(t[1], 4) for t in self.types[name]}
            known = max((s for s in sizes if s), default=0)
            reach, far = 0, None
            for u in self.uses[a]:
                if u.sure and u.width and u.offset >= 0:
                    # `moved` counts the PC's bytes: an array of addresses has half of them on the N64, and in a record
                    # that holds addresses they say nothing about the N64's
                    moved = max(u.moved, 0) // (2 if u.kind == "p" else 1)
                    if u.kind != "p" and any(wider(t) for t in self.types[name]):
                        moved = 0
                    end = u.offset + moved + (u.width if u.kind != "p" else 4)
                    if end > reach:
                        reach, far = end, u
            # Declared as one value, but more can follow it: the code steps on from it, reads behind it, or gives its
            # address to a file that does not name it, which can walk on (func_800DCC9C does), or, if it is no struct,
            # to code outside the set (D_8005D448 is a message queue of Nintendo's, declared as an s32).
            alone = all(t[1][0] != "a" for t in self.types[name])
            stepped = any(u.offset + u.width > known for u in self.uses[a] if u.kind in "id" and u.rw in "rw")
            single = all(t[1][0] in "pid" for t in self.types[name])
            stepped |= single and a in self.outside or alone and (any(
                u.row and u.width or name not in self.files[u.file]["uses"] for u in self.uses[a]))
            if name in SIZES:
                o.size, o.why = SIZES[name][0], "SIZES"
            elif name in self.header and size_of(self.header[name][1], 4):
                o.size, o.why = size_of(self.header[name][1], 4), "port_decls.h"
            elif None in sizes or stepped or reach > known:
                least = max(known, reach, 1)
                ends = self.ends if self.rom.filled(a) else ()
                after = min((e for e in ends if e >= a + least), default=limit)
                o.size = min(limit, after) - a
                o.why = "to the next object" if after >= limit else f"to the data at 0x{after:08X}"
                if least == known and None not in sizes and not stepped and reach <= known:
                    o.why = "declared"
            else:
                o.size, o.why = known, "declared"
            if o.size == 0:
                self.problem(f"{name}: no size. {self._users(name)}")
                o.size = 1
            if reach > o.size:
                self.problem(f"{name}: {far.where()} uses it up to +0x{reach:X}, and it has 0x{o.size:X} bytes "
                             f"({o.why})")
            if known > o.size:
                self.problem(f"{name}: declared with 0x{known:X} bytes, and it has 0x{o.size:X} ({o.why})")
            if a + o.size > limit:
                self.problem(f"{name}: its 0x{o.size:X} bytes ({o.why}) go on behind the next variable at "
                             f"0x{limit:08X}")
        self.order = sorted(self.objects)

    def at(self, a: int) -> Object | None:
        """The object that holds an address."""
        i = bisect.bisect_right(self.order, a) - 1
        o = self.objects[self.order[i]] if i >= 0 else None
        return o if o and a < o.end else None

    def add(self, o: Object) -> None:
        o.section = self.rom.section(o.address)[0]
        self.objects[o.address] = o
        bisect.insort(self.order, o.address)

    # -- 5. Addresses: the descriptions of tools/port_tables.py
    def _tables(self) -> None:
        self.claims = {}
        self.functions: dict = {}         # address -> function, of the function rows
        self.any: list = []               # (address, where): must lie in an object in the end
        self.late: list = []              # claims whose count waits for the other claims
        lists = [(n, GFX) for n in self.tables.DISPLAY_LISTS]
        for name, shape in [*self.tables.TABLES.items(), *lists]:
            a = self.address.get(name)
            if a is None and self.part:
                continue                  # (a variable of another memory configuration)
            if a is None or not self.rom.filled(a):
                self.problem(f"tools/port_tables.py describes {name}, which is no variable in the ROM's data that the "
                             "files use")
                continue
            try:
                self._describe(self.objects[a], shape)
            except Failure as e:
                self.problem(f"{name}: {e}")
        for a, elem, where in self.late:  # values up to the next object
            size = 1 if isinstance(elem, RAW) else Laid(elem).n64
            others = [b for b in (self.starts, sorted(self.ends), sorted(self.claims))]
            end = min([b[i] for b in others for i in [bisect.bisect_right(b, a)] if i < len(b)]
                      + [self.rom.section(a)[2]])
            self.claims[a] = [elem if not isinstance(elem, RAW) else RAW(end - a),
                              1 if isinstance(elem, RAW) else (end - a) // size, where]
        self._place()

    def _describe(self, o: Object, shape) -> None:
        limit = self._limit(o.address) - o.address
        if shape == GFX or isinstance(shape, Arr) and shape.elem == GFX:
            # Arr(n, GFX): a list of exactly n commands, which no command ends (overlay 1's one-command D_800F3930,
            # whose next object starts right behind it; wave C2-data).
            count = self._walk(o.address, o.name, None if shape == GFX else shape.count)
            o.shape, o.size, o.why = (GFX, count), count * 8, "the commands of the list"
        else:
            elem, count = (shape.elem, shape.count) if isinstance(shape, Arr) else (shape, 1)
            row = Laid(elem).n64
            if count == AUTO:
                count = o.size // row
            elif count == ZERO:
                count = self._to_zero(o.address, elem, o.name)
            if count * row != o.size:
                if count * row < o.size and o.why == "declared" or count * row > limit:
                    self.problem(f"{o.name}: its description has {count} rows of 0x{row:X} bytes, and the object has "
                                 f"0x{o.size:X} ({o.why}; room: 0x{limit:X})")
                    count = min(count, limit // row)
                elif abs(o.size - count * row) >= row:
                    o.notes.append(f"0x{o.size:X} bytes by the next object, 0x{count * row:X} by its description")
                o.size, o.why = count * row, "tools/port_tables.py"
            o.shape = (elem, count)
            self._follow(o.address, elem, count, o.name)

    def _to_zero(self, a: int, elem, where: str) -> int:
        laid = Laid(elem)
        width, n = (laid.n64 if laid.n64 < 4 else 4), 0
        while self.rom.filled(a + n * laid.n64 + laid.n64 - 1):
            n += 1
            if not any(self.rom.read(a + (n - 1) * laid.n64, width)):
                return n
        raise Failure(f"{where}: the list at 0x{a:08X} has no closing 0")

    def _follow(self, a: int, elem, count: int, where: str) -> None:
        """Every address in `count` rows at a."""
        laid = Laid(elem)
        fields = [(x, c, t) for x, _, c, t in laid.fields if c in "pfhn"]
        for k in range(count):
            for x, code, target in fields:
                here = a + k * laid.n64 + x
                w = self.rom.word(here)
                text = f"{where}[{k}]" + (f"+0x{x:X}" if laid.n64 != 4 else "")
                if w == 0:
                    continue
                if code == "f":
                    self._function(w, text)
                elif self.rom.section(w) is None or self._code(w):
                    if code != "n" or w >= 0x80000000 and w < 0x80800000:
                        self.problem(f"{text}: 0x{w:08X} is no address of the game's data")
                elif target == ANY:
                    self.any.append((w, text))
                else:
                    self._claim(w, target, text)

    def _function(self, a: int, where: str) -> None:
        names = self.decomp.functions_at(a, f"overlay {self.decomp.overlays[0]}")
        if not names:
            self.problem(f"{where}: 0x{a:08X} is not the start of a function")
        elif self.decomp.function_file[names[0]] not in self.pc:
            self.problem(f"{where}: {names[0]} is not in the PC's file list")
        else:
            self.functions[a] = names[0]

    def _claim(self, a: int, shape, where: str) -> None:
        if not self.rom.filled(a):
            self.problem(f"{where}: 0x{a:08X} lies in memory that starts as zero: describe it with ANY")
            return
        elem, count = (shape.elem, shape.count) if isinstance(shape, Arr) else \
            (VERTEX, shape.count) if isinstance(shape, VTX) else (shape, 1)
        old = self.claims.get(a)
        if old is not None and repr(old[0]) != repr(elem):
            self.problem(f"{where}: reaches 0x{a:08X} as {elem!r}; {old[2]} as {old[0]!r}")
            return
        if elem == GFX:
            if old is None:
                self.claims[a] = [GFX, 0, where]
                self.claims[a][1] = self._walk(a, where)
            return
        if count == AUTO or isinstance(elem, RAW) and elem.size == AUTO:
            if old is not None:
                return
            if isinstance(elem, RAW) or not any(f[2] in "pfhn" for f in Laid(elem).fields):
                self.claims[a] = [elem, 0, where]
                self.late.append((a, elem, where))
                return
            row, end = Laid(elem).n64, self._limit(a)
            for b in (sorted(self.ends), sorted(self.pointed)):
                i = bisect.bisect_right(b, a)
                end = min(end, b[i] if i < len(b) else end)
            first = next(x for x, _, c, _ in Laid(elem).fields if c in "pfhn")
            count = 0
            while a + (count + 1) * row <= end and self._plausible(self.rom.word(a + count * row + first)):
                count += 1
        elif count == ZERO:
            count = self._to_zero(a, elem, where)
        if old is not None and old[1] >= count:
            return
        self.claims[a] = [elem, count, where]
        if not isinstance(elem, RAW):
            self._follow(a, elem, count, f"{where} -> 0x{a:08X}")

    def _plausible(self, w: int) -> bool:
        return w == 0 or self.rom.section(w) is not None or self._code(w)

    def _walk(self, a: int, where: str, length: int | None = None) -> int:
        """The commands of a display list, and claims for what they load; with `length`, exactly that many commands."""
        n = 0
        while True:
            w0, w1 = self.rom.word(a + 8 * n), self.rom.word(a + 8 * n + 4)
            n += 1
            op, here = w0 >> 24, f"{where}, command {n}"
            if op in (0x01, 0xDE, 0xFD, 0xDC, 0xDA):
                t = w1 | 0x80000000
                if w1 >> 24 not in (0x00, 0x80) or self.rom.section(t) is None:
                    raise Failure(f"{here}: 0x{w1:08X} is no address of the game's data")
                if op == 0x01:
                    self._claim(t, VTX((w0 >> 12) & 0xFF), here)
                elif op == 0xDE:
                    self._claim(t, GFX, here)
                elif op == 0xFD:
                    self._claim(t, RAW(AUTO), here)
                else:
                    raise Failure(f"{here}: a matrix or a viewport, which this tool does not describe")
            elif op == 0xDB and (w0 >> 16) & 0xFF == 6:
                raise Failure(f"{here}: sets a segment, which this tool does not describe")
            elif op not in (0x00, 0x02, 0x05, 0x06, 0x07) and op < 0xD7:
                raise Failure(f"{here}: 0x{op:02X} is no command that this tool knows")
            if op == 0xDF or op == 0xDE and (w0 >> 16) & 0xFF == 1 or n == length:
                return n

    def _place(self) -> None:
        """Each claim goes into the object that its address lies in, or becomes an object of its own."""
        for a, (elem, count, where) in sorted(self.claims.items()):
            size = elem.size if isinstance(elem, RAW) else 8 * count if elem == GFX else Laid(elem).n64 * count
            if size <= 0:
                self.problem(f"{where}: nothing fits at 0x{a:08X} before the next object")
                continue
            o = self.at(a)
            if o is None:
                # In memory shared with another configuration whose files name the variable there, it keeps that name:
                # one variable, one row (overlay 5's lists draw overlay 1's vertices D_800F3688, which only overlays
                # 2's and 3's files name).
                name = self.shared_names.get(a) or rom_name(a, self.rom.section(a))
                o = Object(name, a, size, where)
                o.shape = (elem, count)
                limit = self._limit(a)
                if o.end > limit:
                    self.problem(f"{where}: 0x{size:X} bytes at 0x{a:08X} go on into the next variable at "
                                 f"0x{limit:08X}")
                self.add(o)
                continue
            inside = a - o.address
            if o.shape is None:               # an object of values: what is claimed must be values too
                if elem == GFX or not isinstance(elem, RAW) and any(f[2] in "pfhn" for f in Laid(elem).fields):
                    self.problem(f"{where}: reaches addresses in {o.name} at 0x{a:08X}, which has no description in "
                                 "tools/port_tables.py")
                    continue
                o.notes.append((inside, elem, count, where))
                if a + size > o.end:
                    self.problem(f"{where}: 0x{size:X} bytes at 0x{a:08X} go on behind {o.name}, which ends at "
                                 f"0x{o.end:08X}")
                continue
            mine, n = o.shape
            row = 8 if mine == GFX else 1 if isinstance(mine, RAW) else Laid(mine).n64
            same = repr(mine) == repr(elem) or isinstance(mine, RAW) and isinstance(elem, RAW)
            if not same or inside % row:
                self.problem(f"{where}: reaches 0x{a:08X} as {elem!r}, inside {o.name}, which holds {mine!r} ({o.why})")
            elif a + size > o.end:
                if not o.name.startswith("rom_"):
                    self.problem(f"{where}: {count} rows at 0x{a:08X} go on behind {o.name}")
                    continue
                o.size = a + size - o.address
                o.shape = (RAW(o.size), 1) if isinstance(mine, RAW) else (mine, o.size // row)
        for o in list(self.objects.values()):
            if o.shape is None:
                continue
            elem, count = o.shape
            if isinstance(elem, RAW):
                o.kind, o.layout = "raw", part(o.size, 1, 1, [(0, 0, "1")])
            elif elem == GFX:
                o.kind, o.layout, o.pc_size = "gfx", part(count, 8, 16, [(0, 0, "g")]), count * 16
                o.align = 8
            else:
                laid = Laid(elem)
                codes = {f[2] for f in laid.fields}
                o.kind = "table" if codes & set("pfhn") else "data"
                o.pc_size, o.align = laid.pc * count, laid.pc_align
                o.layout = part(count, laid.n64, laid.pc, [f[:3] for f in laid.fields])
            if any(t[0][0] for t in self.types.get(o.name, ())):
                o.pc_type = self._type(o.name)

    def _type(self, name: str) -> str:
        if name in self.header:
            return self.header[name][2]
        texts = Counter(t[2] for t in self.types.get(name, ()) if any(k == "p" for _, _, k in scalars(base(t[0]), 8)))
        return texts.most_common(1)[0][0] if texts else "-"

    # -- 4. Widths
    def uses_of(self, o: Object) -> list:
        """Everything the code does with an object, with offsets from its start."""
        out = []
        i = bisect.bisect_left(self.bases, o.address)
        while i < len(self.bases) and self.bases[i] < o.end:
            b = self.bases[i]
            out += [(b - o.address + u.offset, u) for u in self.uses[b]]
            i += 1
        return out

    def rows_of(self, o: Object, table: dict) -> list:
        return [(b, v) for b, v in table.items() if o.address <= b < o.end]

    def _values(self) -> None:
        self.bases = sorted(self.uses)
        self.unread: list = []
        for a in list(self.order):
            o = self.objects[a]
            if not self.rom.filled(a):
                continue
            if o.shape is not None:
                self._agree(o)
                continue
            for t in self.types[o.name]:
                o.align = max(o.align, align_of(t[0], 8))
            uses = self.uses_of(o)
            wide = any(wider(t) for t in self.types[o.name])
            place = self.memory.name(o.name, True) if _NAME.match(o.name) else (("g",), 0)
            record = place[0][0] == "R" and port_layouts.RECORDS[place[0][1]]["rule"] == port_layouts.N64_LAYOUT
            if wide or record or any(u.kind == "p" and u.rw in "rw" for _, u in uses):
                why = ("declared with addresses" if wide else "a record with a handle" if record else
                       "read as an address")
                if not self.open_tables:
                    self.problem(f"{o.name}: holds addresses ({why}), and tools/port_tables.py does not describe it")
                o.kind, o.layout = "table", "?"
                o.pc_type = self._type(o.name)
                continue
            try:
                self._widths(o, uses)
            except Failure as e:
                self.problem(f"{o.name}: {e}")
                o.codes = [(i, "1") for i in range(o.size)]
            o.kind, o.pc_size = o.kind or "data", o.size
            o.layout = parts(o.codes)
            if o.name in self.header:
                o.pc_type = self.header[o.name][2]

    def _read(self, o: Object, uses: list) -> list:
        """[(offset, width, whether the code steps, where, the size of a step or 0, how far it steps or 0)]: the reads
        that decide the widths."""
        out = []
        for offset, u in uses:
            if u.kind in "id" and u.width and u.rw in "rw" and (o.name, u.file) not in NARROW:
                out.append((offset, u.width, u.steps, u.where(), u.row if u.row >= max(u.width, 2) else 0, u.moved))
        for inside, elem, count, where in (n for n in o.notes if isinstance(n, tuple)):
            if not isinstance(elem, RAW):
                laid = Laid(elem)
                out += [(inside + x, int(c), count > 1, where, laid.n64, (count - 1) * laid.n64)
                        for x, _, c, _ in laid.fields]
        return out

    def _widths(self, o: Object, uses: list) -> None:
        reads = self._read(o, uses)
        raw = [w for _, v in self.rows_of(o, self.big_endian) for _, _, w in v] \
            + [n[3] for n in o.notes if isinstance(n, tuple) and isinstance(n[1], RAW)]
        if raw:
            wider = [r for r in reads if r[1] > 1]
            if wider:
                raise Failure(f"{wider[0][3]} reads +0x{wider[0][0]:X} as a {wider[0][1]}-byte value in the PC's "
                              f"order, and {raw[0]} needs the N64's order")
            o.kind, o.codes = "raw", [(i, "1") for i in range(o.size)]
            return
        if o.name in LAYOUTS:
            shapes, _ = LAYOUTS[o.name]
            codes: list = []
            for count, shape in shapes:
                laid, at = Laid(shape), len(codes)
                for k in range(count):
                    codes += self._codes(laid.n64, [(x, int(c)) for x, _, c, _ in laid.fields], at + k * laid.n64)
            if len(codes) != o.size:
                raise Failure(f"its entry in LAYOUTS has 0x{len(codes):X} bytes, the object 0x{o.size:X}")
            for offset, width, steps, where, _, _ in reads:
                if not steps and 0 <= offset < o.size and codes[offset] != (offset, str(width)):
                    raise Failure(f"{where} reads +0x{offset:X} as a {width}-byte value, and LAYOUTS says otherwise")
            o.codes = codes
            return
        views, bytes_only = {}, False     # (size of one, its values) -> the files that declare it so
        for pc, n64, text, file in self.types[o.name]:
            one = base(n64)
            values = tuple((x, w) for x, w, _ in scalars(one, 4))
            if one[0] == "r" and one[5]:
                raise Failure(f"{file} declares it with bit-fields, whose places are the compiler's choice")
            if not values or size_of(one, 4) == 1:
                bytes_only = True
                continue
            views.setdefault((size_of(one, 4), values), []).append(f"{file} ({text})")
        fit = {v: f for v, f in views.items() if all((x % v[0], w) in v[1] for x, w, *_ in reads)}
        if fit:
            all_codes = {}
            for (size, values), files in fit.items():
                all_codes[tuple(self._repeat(o.size, size, values))] = files
            if len(all_codes) > 1:
                raise Failure("files declare it with different widths, and what the code reads fits each: "
                              + "; ".join(f[0] for f in all_codes.values()))
            o.codes = list(next(iter(all_codes)))
        elif not reads:
            o.codes = [(i, "1") for i in range(o.size)]
            self.unread.append(o)
        else:
            o.codes = self._from_reads(o, reads)
        if not reads and not bytes_only:
            self.unread.append(o)
        for x, w, _, where, row, far in reads:        # every step that the code can take must find the same width
            for at in range(x, min(x + far + 1, o.size) if far else o.size, row) if row else [x]:
                if 0 <= at and at + w <= o.size and o.codes[at] != (at, str(w)):
                    raise Failure(f"{where} reads a {w}-byte value at +0x{x:X}"
                                  + (f" and every 0x{row:X} bytes from there" if row else "") + f", but +0x{at:X} is "
                                  f"part of a {o.codes[at][1]}-byte value")

    @staticmethod
    def _codes(size: int, values, at: int) -> list:
        """The codes of `size` bytes that start at `at`; bytes of no value count as single bytes."""
        out = [(at + i, "1") for i in range(size)]
        for x, w in values:
            for i in range(x, min(x + w, size)):
                out[i] = (at + x, str(w))
        return out

    def _repeat(self, total: int, size: int, values) -> list:
        out: list = []
        while len(out) < total:
            out += self._codes(size, values, len(out))
        if len(out) > total:                  # the last row is cut off: the bytes behind a value's end are bytes
            out = [c if c[0] + int(c[1]) <= total else (i, "1") for i, c in enumerate(out[:total])]
        return out

    def _from_reads(self, o: Object, reads: list) -> list:
        widths = {w for _, w, *_ in reads}
        if len(widths) == 1:
            w = widths.pop()
            odd = [r for r in reads if r[0] % w]
            if odd:
                raise Failure(f"{odd[0][3]} reads a {w}-byte value at +0x{odd[0][0]:X}, between two others")
            return self._repeat(o.size, w, ((0, w),))
        rows = sorted({s for _, v in self.rows_of(o, self.steps) for s in v if s <= o.size})
        tries = rows or [o.size]
        clash = next(((x, w) for x, w, *_ in reads if x < 0), None)
        if clash:
            raise Failure(f"its reads have {len(widths)} widths and one starts before it ({clash[0]}): say in LAYOUTS "
                          "what lies where")
        for size in sorted({math.gcd(*tries), *tries}):
            if size < max(widths):
                continue
            values, clash = {}, None
            for x, w, _, where, _, _ in sorted(reads):
                x %= size
                for y, (v, other) in values.items():
                    if x < y + v and y < x + w and (x, w) != (y, v):
                        clash = (where, x, w, other, y, v)
                if x % w:
                    clash = (where, x, w, where, x, w)
                values.setdefault(x, (w, where))
            if clash is None:
                o.notes.append(f"rows of 0x{size:X} bytes, as the code steps")
                return self._repeat(o.size, size, tuple((x, w) for x, (w, _) in sorted(values.items())))
        where, x, w, other, y, v = clash or ("", 0, 0, "", 0, 0)
        raise Failure(f"{where} reads a {w}-byte value at +0x{x:X}, and {other} a {v}-byte value at +0x{y:X} (rows "
                      "tried: " + ", ".join(f"0x{r:X}" for r in rows) + ")")

    def _agree(self, o: Object) -> None:
        """The reads of an object that tools/port_tables.py describes, against its description."""
        elem, _ = o.shape
        if elem == GFX or isinstance(elem, RAW):
            return
        laid = Laid(elem)
        fields = {x: 4 if c in "pfhn" else int(c) for x, _, c, _ in laid.fields}
        numbers_or_addresses = {x for x, _, c, _ in laid.fields if c == "n"}   # N(): pointer-wide on the PC
        address = {x for x, _, c, _ in laid.fields if c in "pfhn"}
        for offset, u in self.uses_of(o):
            if u.rw not in "rw" or not u.width or (o.name, u.file) in NARROW:
                continue
            width = 4 if u.kind == "p" else u.width
            step = u.row // (2 if u.kind == "p" else 1) if u.row >= max(u.width, 2) and (
                laid.n64 == laid.pc or u.kind == "p" and laid.n64 == 4) else 0
            places = {(offset + k * step) % laid.n64 for k in range(laid.n64 if step else 1)}
            for x in sorted(places):
                if x in numbers_or_addresses and u.kind != "p" and u.width == 8:
                    continue              # an N() field read whole as a pointer-wide integer (uptr): right on the PC
                if fields.get(x) != width or (u.kind == "p") != (x in address) and u.width != 4:
                    self.problem(f"{u.where()} reads {o.name}+0x{x:X} as a {u.width}-byte "
                                 f"{'address' if u.kind == 'p' else 'value'}, and its description ({o.why}) says "
                                 "otherwise")
                    break

    # -- Memory that starts as zero
    def _zero(self) -> None:
        for o in self.objects.values():
            if self.rom.filled(o.address):
                continue
            o.kind, o.pc_size = "zero", o.size
            views = {}
            if o.name in self.header:
                o.pc_type = self.header[o.name][2]
            for pc, n64, text, file in self.types[o.name]:
                o.align = max(o.align, align_of(pc, 8))
                one8, one4 = base(pc), base(n64)
                a, b = scalars(one4, 4), scalars(one8, 8)
                if [x[:2] for x in a] != [x[:2] for x in b]:
                    # A struct that a file declares again for the PC can hold padding written for the PC. Its layout
                    # with 4-byte addresses is then not the N64's, and rows of it do not fill the object.
                    if o.size % size_of(one4, 4) or o.name in self.header and "port_decls.h" not in file and \
                            size_of(base(self.header[o.name][0]), 8) == size_of(one8, 8):
                        continue
                    key = (size_of(one4, 4), size_of(one8, 8), tuple(
                        (x, y, ("p" if k == "p" else "n") if v != w else str(w))
                        for (x, w, _), (y, v, k) in zip(a, b)))
                    views.setdefault(key, []).append((file, text))
            if not views:
                if any(wider(t) for t in self.types[o.name]):
                    self.problem(f"{o.name}: holds addresses, and no file's type gives its N64 layout")
                continue
            # every file's view of the whole object must put the same addresses at the same places
            whole = {}
            for (n64, pc, fields), files in views.items():
                span = tuple((k * n64 + x, k * pc + y) for k in range(max(o.size // n64, 1)) for x, y, c in fields
                             if c in "pn")
                whole.setdefault((o.size // n64 * pc, span), []).extend(files)
            if len(whole) > 1:
                self.problem(f"{o.name}: files give it different layouts with addresses: "
                             + "; ".join(f"{f[0][0]} ({f[0][1]}, 0x{k[0]:X} bytes)" for k, f in whole.items()))
            (n64, pc, fields), files = max(views.items(), key=lambda v: (v[0][0], len(v[1])))
            count, rest = divmod(o.size, n64)
            if rest and o.why == "declared" or not count:
                self.problem(f"{o.name}: 0x{o.size:X} bytes are no whole number of rows of 0x{n64:X} ({files[0][0]})")
                continue
            o.size, o.pc_size, o.layout = count * n64, count * pc, part(count, n64, pc, fields)
            if o.pc_type == "-" and len({t for _, t in files}) == 1:
                o.pc_type = files[0][1]

    def _others(self) -> None:
        self.rows: list = []
        for a, name in self.functions.items():
            self.rows.append((a, name, name))
        area = f"overlay {self.decomp.overlays[0]}"
        for f in self.pc.values():        # another name of a function
            for name, _, _ in f["calls"]:
                if name.startswith("D_") and name not in self.decomp.function_file:
                    for real in self.decomp.functions_named(name, area)[:1]:
                        self.rows.append((self.decomp.function_vram[real], name, real))
        for name, (n64, pc) in PORT_DEFINES.items():
            if name in self.used:
                o = Object(name, int(name[2:10], 16), n64, "PORT_DEFINES")
                o.section, o.kind, o.pc_size = "other", "port", pc
                o.align = max([align_of(t[0], 8) for t in self.types[name]] + [1])
                self.objects[o.address] = o
            elif not self.part and name not in CHOICES_BEYOND_MATCH:
                self.problem(f"PORT_DEFINES names {name}, which no file uses")

    # -- 6. The checks
    def _check(self) -> None:
        for table, what in ((SIZES, "SIZES"), (LAYOUTS, "LAYOUTS"), (MOVED, "MOVED")):
            for name in table:
                if name not in self.address and not self.part and name not in CHOICES_BEYOND_MATCH:
                    self.problem(f"{what} names {name}, which no file uses")
        for name, file in NARROW:
            if self.part and (name not in self.address or file not in self.pc):
                continue                  # (checked over all the memory configurations)
            if not self.part and name not in self.address and name in CHOICES_BEYOND_MATCH:
                continue                  # (a choice for files beyond this set)
            if name not in self.address or file not in self.pc or name not in self.pc[file]["uses"] and not any(
                    u.file == file for u in self.uses[self.address[name]]):
                self.problem(f"NARROW names {name} in {file}, which does not use it")
        outside = self.outside_overlays()
        objects = sorted((o for o in self.objects.values() if o.kind != "port" and o.name not in outside),
                         key=lambda o: o.address)
        for o, after in zip(objects, objects[1:]):
            if o.end > after.address and o.section == after.section:
                self.problem(f"{o.name} (0x{o.address:08X} to 0x{o.end:08X}) and {after.name} overlap")
        for o in objects:
            if o.end > self.rom.section(o.address)[2]:
                self.problem(f"{o.name} goes on behind the end of {o.section}")
            if o.address % min(o.align, 8) and o.pc_size == o.size:
                self.problem(f"{o.name}: its type needs {o.align}-byte alignment, and it lies at 0x{o.address:08X}")
            if o.layout not in "-?":
                rows = [p.split(":") for p in o.layout.split(";")]
                if sum(int(r[0], 16) * int(r[1], 16) for r in rows) != o.size or sum(
                        int(r[0], 16) * int(r[2], 16) for r in rows) != o.pc_size:
                    self.problem(f"{o.name}: its layout does not add up to its size ({o.layout})")
        for a, where in self.any:
            if self.at(a) is None:
                self.problem(f"{where}: 0x{a:08X} lies in no object: describe what is there, instead of ANY")

    def section_lines(self) -> list:
        return [f"# section\t{n}\t{lo:08X}\t{hi:08X}\trom\t{'-' if rom is None else f'{rom:x}'}\n"
                for n, lo, hi, rom in self.rom.sections]

    def row_lines(self) -> list:
        """(address, name, the row's text) for each row of the table."""
        rows = [(o.address, o.name, o.row()) for o in self.objects.values()]
        rows += [(a, name, f"{name}\t{a:08X}\tcode\t0\t0\t0\tfunc\t{real}\t-") for a, name, real in set(self.rows)]
        return rows

    def text(self) -> str:
        lines = self.section_lines()
        lines.append("# name\taddress\tsection\tn64_bytes\tpc_bytes\talign\tkind\tlayout\tpc_type\n")
        return HEADER + "".join(lines) + "".join(r[2] + "\n" for r in sorted(self.row_lines()))


# ---------------------------------------------------------------------------------------------------------------------
# --verify: the values in the ROM, turned as the table says. It prints hints, and never a value
# ---------------------------------------------------------------------------------------------------------------------
def expand(o: Object) -> list:
    """[(N64 offset, code)] of every field of an object."""
    out, at = [], 0
    for p in o.layout.split(";"):
        count, n64, _, fields = p.split(":")
        fields = [(int(x, 16), c) for x, _, c in (f.split(".") for f in fields.split(","))]
        for _ in range(int(count, 16)):
            out += [(at + x, c) for x, c in fields]
            at += int(n64, 16)
    return out


def odd_float(b: bytes) -> bool:
    v = struct.unpack(">f" if len(b) == 4 else ">d", b)[0]
    return v != v or v != 0 and not 1e-12 < abs(v) < 1e12


def looks_swapped(values: list, width: int) -> bool:
    """Whether a list of whole numbers is much closer to 0 with its bytes the other way round."""
    values = [v for v in values if any(v)]
    if len(values) < 6:
        return False
    size = [sum(math.log2(abs(int.from_bytes(v, order, signed=True)) + 1) for v in values)
            for order in ("big", "little")]
    return size[0] > size[1] * 1.6 and size[0] / len(values) > width * 4


def verify(d: Data) -> list:
    hints = []
    for o in sorted(d.objects.values(), key=lambda o: o.address):
        if not o.size or o.kind not in ("data", "table") or not d.rom.filled(o.address):
            continue
        data, fields = d.rom.read(o.address, o.size), expand(o)
        floats = {x for x, u in d.uses_of(o) if u.kind == "d" and not u.steps}
        kinds = {u.kind for _, u in d.uses_of(o) if u.width == 4 and u.kind in "id"} or {
            k for t in d.types.get(o.name, ()) for _, w, k in scalars(base(t[1]), 4) if w == 4}
        bad = [x for x, c in fields if c == "8" and odd_float(data[x:x + 8]) or c == "4" and (
            kinds == {"d"} or x in floats) and odd_float(data[x:x + 4])]
        if bad:
            hints.append(f"{o.name}: {plural(len(bad), 'float')} that is no usual number, the first at +0x{bad[0]:X}")
        for w in (2, 4):
            values = [data[x:x + w] for x, c in fields if c == str(w)]
            if w == 2 or kinds != {"d"} and any(odd_float(v) for v in values):     # (an s32 can hold a float's bits)
                if looks_swapped(values, w):
                    hints.append(f"{o.name}: its {w}-byte values look swapped")
        if o.kind == "data" and {c for _, c in fields} == {"1"} and o.size >= 16:
            high, low = data[0:o.size & ~1:2], data[1:o.size:2]
            empty = [sum(b in (0, 0xFF) for b in half) / len(half) for half in (high, low)]
            if empty[0] > 0.95 and empty[1] < 0.4:
                hints.append(f"{o.name}: its bytes look like 16-bit values")
        addresses = [x for x in range(-o.address % 4, o.size - 3, 4) if d.rom.word(o.address + x) in d.pointed]
        if o.kind == "data" and addresses and not OVERLAY_TABLE[0] <= o.address < OVERLAY_TABLE[1]:
            hints.append(f"{o.name}: the word at +0x{addresses[0]:X} looks like an address of the game's data")
    return hints


def leftovers(d: Data) -> list:
    """The bytes of the ROM's data that are not 0 and lie in no object, as (address, end, the object before)."""
    out = []
    for name, lo, hi, offset in d.rom.sections:
        if offset is None:
            continue
        inside = [o for o in sorted(d.objects.values(), key=lambda o: o.address) if o.section == name]
        for o, after in zip(inside, [*[x.address for x in inside[1:]], hi]):
            gap = d.rom.read(o.end, after - o.end) if after > o.end else b""
            if any(gap):
                first = next(i for i, b in enumerate(gap) if b)
                out.append((o.end + (first & ~3), o.end + len(gap.rstrip(b"\0")), o.name))
    return out


def explain(d: Data, name: str) -> None:
    o = next((o for o in d.objects.values() if o.name == name), None)
    if o is None:
        m = _NAME.match(name)
        holder = d.at(int(m.group(1), 16)) if m else None
        raise Failure(f"{name}: no object of the table" + (f"; its address lies in {holder.name}" if holder else ""))
    print(o.row())
    print(f"  size: {o.why}; next variable +0x{d._limit(o.address) - o.address:X}")
    for pc, n64, text, file in d.types.get(name, ()):
        print(f"  declared {text} in {file}")
    for offset, u in sorted(d.uses_of(o), key=lambda x: (x[0], x[1].file, x[1].line)):
        print(f"  {u.where()}: {u.rw} {u.width} bytes {u.kind} at +0x{offset:X}"
              + (f", every 0x{u.row:X}" if u.row > 1 else "") + ("" if u.sure else " (one of several places)"))


# ---------------------------------------------------------------------------------------------------------------------
def names_in_game_files(root: Path) -> set:
    """Every D_ name (with its overlay mark, if any) that any C file of the game's src/ writes."""
    names: set = set()
    for path in (root / "src").rglob("*.c"):
        names.update(re.findall(r"\bD_[0-9A-F]{8}(?:_ovl\d)?\b", path.read_text(errors="replace")))
    return names


def load_tables(path: Path, set_name: str = "match"):
    """tools/port_tables.py, or a copy of it. For every set but "match" its TABLES and DISPLAY_LISTS also hold
    BEYOND_MATCH_TABLES and BEYOND_MATCH_DISPLAY_LISTS: the descriptions of data that only files beyond the developer
    match read."""
    if not path.is_file():
        return argparse.Namespace(TABLES={}, DISPLAY_LISTS=[])
    spec = importlib.util.spec_from_file_location("port_tables", path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    for name in ("TABLES", "DISPLAY_LISTS"):
        if not hasattr(module, name):
            raise Failure(f"{path}: has no {name}")
    beyond_tables = getattr(module, "BEYOND_MATCH_TABLES", {})
    beyond_lists = getattr(module, "BEYOND_MATCH_DISPLAY_LISTS", [])
    twice = sorted((set(beyond_tables) & set(module.TABLES)) | (set(beyond_lists) & set(module.DISPLAY_LISTS)))
    if twice:
        raise Failure(f"{path}: {', '.join(twice)} stand in BEYOND_MATCH_... and in TABLES or DISPLAY_LISTS too")
    if set_name != "match":
        module.TABLES = {**module.TABLES, **beyond_tables}
        module.DISPLAY_LISTS = [*module.DISPLAY_LISTS, *beyond_lists]
    return module


def summary(d: Data) -> str:
    rows = [r.split("\t") for r in d.text().splitlines() if not r.startswith("#")]
    kinds = Counter((r[2], r[6]) for r in rows)
    return ", ".join(f"{s} {k} {n}" for (s, k), n in sorted(kinds.items()))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--decomp", type=Path, default=Path(__file__).resolve().parent.parent,
                    help="the decompilation's folder (default: %(default)s)")
    ap.add_argument("--set", default="match", metavar="NAME", help="the program (tools/port_filelist.py --set)")
    ap.add_argument("--check", action="store_true", help="compare with the file instead of writing it")
    ap.add_argument("--verify", action="store_true", help="also look at the ROM's values and print hints")
    ap.add_argument("--explain", nargs="+", default=[], metavar="NAME",
                    help="print what the tool knows about a variable")
    ap.add_argument("--self-test", action="store_true", help="planted mistakes in a copy, each of which must be found")
    ap.add_argument("--open", action="store_true", help="write the table although address tables lack a description")
    ap.add_argument("--output", type=Path, metavar="FILE", help="write FILE instead of port/game_vars.tsv")
    ap.add_argument("--tables", type=Path, metavar="FILE", help="the descriptions, instead of tools/port_tables.py")
    ap.add_argument("--clang", default="clang", help="the clang to run (default: %(default)s)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1, help="files read at a time (default: %(default)s)")
    a = ap.parse_args()
    try:
        return self_test(a) if a.self_test else run(a)
    except Failure as e:
        print(f"port_data: error: {e}", file=sys.stderr)
    except KeyboardInterrupt:
        print("port_data: stopped before it finished", file=sys.stderr)
    except Exception:
        traceback.print_exc()
        print("port_data: error: the error above is a fault in tools/port_data.py itself, or an input it cannot read",
              file=sys.stderr)
    return 2


def collect(a, root: Path) -> tuple:
    port_calls.same_flags(root)
    decomp = port_calls.Decomp(root, a.set)
    clang = shutil.which(a.clang)
    if clang is None:
        raise Failure(f"{a.clang}: not found (name another with --clang)")
    facts = read_files(clang, root, port_calls.read_file_set(root, None, a.set), a.jobs)
    port_layouts.unreadable(facts)
    return facts, decomp


def out_of_date(path: Path, text: str) -> bool:
    return not path.is_file() or path.read_text(encoding="utf-8") != text


def run(a) -> int:
    root = a.decomp.resolve()
    facts, decomp = collect(a, root)
    tables = load_tables(a.tables or root / "tools" / "port_tables.py", a.set)
    configurations = decomp.memory_configurations()
    if len(configurations) > 1:
        return run_configurations(a, root, facts, tables, configurations)
    d = Data(root, facts, decomp, tables, a.open)
    for name in a.explain:
        explain(d, name)
    if d.problems:
        for p in d.problems:
            print(f"port_data: {p}", file=sys.stderr)
        raise Failure(f"{plural(len(d.problems), 'problem')}, so the table is not written")
    if a.explain:
        return 0
    out, text = a.output or root / "port" / "game_vars.tsv", d.text()
    if a.check:
        if out_of_date(out, text):
            print(f"port_data: {out} is out of date: run tools/port_data.py and commit it", file=sys.stderr)
            return 1
    else:
        out.parent.mkdir(exist_ok=True)
        out.write_text(text, encoding="utf-8", newline="\n")
    print(f"port_data: {out}: {'up to date' if a.check else 'written'}; {summary(d)}")
    if a.verify:
        hints, left = verify(d), leftovers(d)
        for h in hints:
            print(f"hint: {h}")
        for lo, hi, name in left:
            print(f"in no object: 0x{lo:08X} to 0x{hi:08X}, behind {name}")
        print(f"port_data: {plural(len(hints), 'hint')}, {plural(len(left), 'piece')} of data in no object")
    return 0



class SharedFacts:
    """What the files of one memory configuration say about the game's memory (the first half of Data's work), copied
    before Data.share() adds anything to it, so that every other configuration takes exactly this configuration's own
    facts from it, and none twice."""

    def __init__(self, d: Data):
        self.rom = d.rom
        self.files = dict(d.pc)
        self.names = dict(d.address)                    # name -> address, of the names its files use
        defined_at = {int(m.group(1), 16) for m in map(_NAME.match, d.defined) if m}
        self.starts = set(d.address.values()) | defined_at
        self.types = {name: list(found) for name, found in d.types.items()}
        self.uses = {address: list(uses) for address, uses in d.uses.items()}
        self.steps = {address: {size: set(places) for size, places in sizes.items()}
                      for address, sizes in d.steps.items()}
        self.big_endian = {address: list(reads) for address, reads in d.big_endian.items()}
        self.drawn = {address: set(places) for address, places in d.drawn.items()}
        self.outside = {address: set(functions) for address, functions in d.outside.items()}

    def shares_memory(self, rom: Rom, address: int) -> bool:
        """Whether an address lies in memory that this configuration and the one of `rom` share: the same section
        (the main program's data or BSS, or overlay 1's) in both."""
        section = rom.section(address)
        return section is not None and section == self.rom.section(address)


# The words of a problem of merge_rows() for a variable whose rows differ in their section alone.
SECTION_ONLY = "its section alone differs between memory configurations"


def merge_rows(parts: list) -> tuple:
    """The rows of run_configurations()'s memory configurations as one table. parts: [(the configuration's label,
    [(address, name, the row's text), ...])]. Returns (the problems, name -> its row's text -> the configurations).
    A variable that two configurations give (the main program's, or overlay 1's) must have one row: a name with two is
    a problem. Data.share() has already given every configuration the same facts about the memory they share, so a
    name with two rows there is a real conflict (a variable that one configuration's files declare larger than a name
    that another's use behind it), and a name with two rows elsewhere is one that two overlays that never meet both
    use (a collision). One whose rows differ in their section alone is told apart (SECTION_ONLY): a variable of overlay
    1 in the zeroed memory above it, which lies in the BSS of whichever of overlays 2, 3 and 5 is loaded (D_8015A932);
    the table has one section for each row, so the port must still decide where such a variable goes."""
    rows: dict = defaultdict(lambda: defaultdict(list))
    names_at: dict = defaultdict(set)     # (address, section) -> the names that rows give it
    for label, lines in parts:
        for address, name, row in lines:
            rows[name][row].append(label)
            cells = row.split("\t")
            names_at[(int(cells[1], 16), cells[2])].add(name)
    problems = [f"{' and '.join(sorted(names))} name the same address 0x{address:08X} of {section} in different "
                "memory configurations: one variable must have one name"
                for (address, section), names in sorted(names_at.items()) if len(names) > 1 and section != "code"]
    for name, texts in sorted(rows.items()):
        if len(texts) < 2:
            continue
        others = {tuple(c for k, c in enumerate(text.split("\t")) if k != 2) for text in texts}
        if len(others) == 1 and name in OVERLAYS_BSS:
            fields = next(iter(texts)).split("\t")
            fields[2] = "overlays.bss"
            labels = [label for found in texts.values() for label in found]
            rows[name] = defaultdict(list, {"\t".join(fields): labels})
            continue
        what = SECTION_ONLY if len(others) == 1 else "its row differs between memory configurations"
        problems.append(f"{name}: {what}: "
                        + "; ".join(f"{' / '.join(labels)}: {text}" for text, labels in texts.items()))
    return problems, rows


def run_configurations(a, root: Path, facts: list, tables, configurations: list) -> int:
    """run() for a program whose overlays are not all in memory together (the set "boot"). Overlays that never meet
    put their data at the same addresses, and this tool keys the game's data by address, so it works each memory
    configuration out on its own: the main program's files (but a file that MAIN_VIEWS gives a view only in the
    configurations of its view: port_calls.Decomp.runs_in()) with those of overlays that can be loaded together, each
    configuration with its own map from addresses to functions, so that a table of one overlay never names another
    overlay's function at the same address.

    The memory that configurations share (the main program's; overlay 1's beside overlays 2, 3 and 5) holds the same
    variables in each, so first every configuration reads its files (the first half of Data), then each takes in what
    the others' files say about that memory (Data.share(): their names, declarations and uses there), and only then
    works out its rows (Data.finish()). A variable there gets its row by the rule of one configuration over all of
    them: the largest declaration of any file, at least as far as any use reaches, its widths from every read.

    The table is the rows of all of them: a variable that two configurations give must have the same row in both,
    else that is a problem too (merge_rows(): a name that two overlays that never meet both use, or a real conflict
    in shared memory). The choices that name a variable are checked over all the configurations. The table goes to
    port/game_vars_SET.tsv, not to the match's port/game_vars.tsv, unless --output names another file."""
    parts, problems, where = [], [], defaultdict(list)
    for overlays in configurations:
        part = port_calls.Decomp(root, a.set, False, overlays)
        label = "the main program with " + " and ".join(f"overlay {ov}" for ov in overlays)
        d = Data(root, [f for f in facts if part.runs_in(f["file"], overlays)], part, tables, a.open, part=True)
        parts.append((label, d))
    own_facts = [SharedFacts(d) for _, d in parts]      # each configuration's own, before any sharing
    for (label, d), own in zip(parts, own_facts):
        d.share([other for other in own_facts if other is not own])
        d.finish()
        for p in d.problems:
            if p not in where:
                problems.append(p)
            where[p].append(label)
        for name in a.explain:
            if name in d.address or name in d.used:
                print(f"port_data: in {label}:")
                explain(d, name)
    used = set().union(*(d.address for _, d in parts))
    # A choice or description for a variable that only files outside this set use (overlay 3's, read with the set
    # "devboot") is for another set, not stale: stale is a name that no game file uses at all.
    anywhere = names_in_game_files(root)
    extra = [f"{what} names {name}, which no file uses" for table, what in
             ((SIZES, "SIZES"), (LAYOUTS, "LAYOUTS"), (MOVED, "MOVED"), (PORT_DEFINES, "PORT_DEFINES"),
              (OVERLAYS_BSS, "OVERLAYS_BSS"))
             for name in table if name not in used and name not in anywhere
             and not (what == "PORT_DEFINES" and any(name in d.used for _, d in parts))]
    extra += [f"tools/port_tables.py describes {name}, which is no variable in the ROM's data that the files use"
              for name in [*tables.TABLES, *tables.DISPLAY_LISTS] if name not in used and name not in anywhere]
    extra += [f"NARROW names {name} in {file}, which no file of the program uses" for name, file in NARROW
              if name not in used and name not in anywhere]
    sections: dict = {}
    for label, d in parts:
        for line in d.section_lines():
            sections.setdefault(line, None)
    moved, rows = merge_rows([(label, d.row_lines()) for label, d in parts])
    extra += moved
    shared_bss = [int(row.split("\t")[1], 16) for texts in rows.values() for row in texts
                  if row.split("\t")[2] == "overlays.bss"]
    if shared_bss:
        # the span of the overlays' BSS sections that hold such a variable in some configuration
        spans = [(lo, hi) for _, d in parts for name, lo, hi, _ in d.rom.sections
                 if name.startswith("ovl") and name.endswith(".bss") and any(lo <= a < hi for a in shared_bss)]
        lo, hi = min(x for x, _ in spans), max(y for _, y in spans)
        sections.setdefault(f"# section\toverlays.bss\t{lo:08X}\t{hi:08X}\trom\t-\n", None)
    for p in problems:
        print(f"port_data: {p}" + (f" ({'; '.join(where[p])})" if len(where[p]) < len(parts) else ""),
              file=sys.stderr)
    for p in extra:
        print(f"port_data: {p}", file=sys.stderr)
    counts = ", ".join(f"{label}: {plural(len(d.problems), 'problem')}" for label, d in parts)
    only = sum(1 for p in moved if SECTION_ONLY in p)
    print(f"port_data: set {a.set}, {len(parts)} memory configurations ({counts}); "
          f"{plural(len(problems), 'problem')} in all, and {len(extra)} that need every configuration (of them "
          f"{plural(len(moved) - only, 'variable')} whose row differs between configurations, and {only} whose "
          "section alone does)", file=sys.stderr)
    if problems or extra:
        # findings of a measurement, all printed above: exit status 1, so that a script can tell them from a tool that
        # cannot run (2)
        print(f"port_data: {plural(len(problems) + len(extra), 'problem')}, so the table is not written",
              file=sys.stderr)
        return 1
    if a.explain:
        return 0
    lines = list(sections) + ["# name\taddress\tsection\tn64_bytes\tpc_bytes\talign\tkind\tlayout\tpc_type\n"]
    body = sorted((int(row.split("\t")[1], 16), name, row) for name, texts in rows.items() for row in texts)
    out = a.output or root / "port" / f"game_vars_{a.set}.tsv"
    text = HEADER + "".join(lines) + "".join(r[2] + "\n" for r in body)
    if a.check:
        if out_of_date(out, text):
            print(f"port_data: {out} is out of date: run tools/port_data.py --set {a.set} and commit it",
                  file=sys.stderr)
            return 1
    else:
        out.parent.mkdir(exist_ok=True)
        out.write_text(text, encoding="utf-8", newline="\n")
    print(f"port_data: {out}: {'up to date' if a.check else 'written'}; "
          + "; ".join(f"{label}: {summary(d)}" for label, d in parts))
    return 0


# ---------------------------------------------------------------------------------------------------------------------
# --self-test: the negative controls
# ---------------------------------------------------------------------------------------------------------------------
# Each control changes a copy of the sources (a file is added, named as overlay 4's are) or one of the tool's inputs,
# and names the problem that must then stop the tool. "row" names the line that the table must then hold instead.
ADDED = "src/ovl4/func_80FFFF00.c"
FUNCTION = '#include "common.h"\n%s\nvoid func_80FFFF00(s32 i) {\n    %s\n}\n'
CONTROLS = [
    {"title": "a 4-byte read of 16-bit values", "expect": ("D_80048AA4", "a 4-byte value"),
     "add": FUNCTION % ("extern s16 D_80048AA4[];\nextern s32 D_80159628;",
                        "D_80159628 = *(s32 *)&D_80048AA4[i * 2];")},
    {"title": "a 1-byte read of a 16-bit value through a pointer", "expect": ("D_80048AA4", "a 1-byte value"),
     "add": FUNCTION % ("extern s16 D_80048AA4[];\nextern s32 D_80159628;",
                        "u8 *p = (u8 *)D_80048AA4 + 1;\n    D_80159628 = *p;")},
    {"title": "bytes that only a cast reads as 16-bit values", "row": ("D_800410B0", "data\t9d0:2:2:0.0.2"),
     "add": FUNCTION % ("extern char D_800410B0[];\nextern s32 D_80159628;",
                        "char *p = D_800410B0;\n    D_80159628 = ((s16 *)p)[i];")},
    {"title": "a struct copied out of bytes", "row": ("D_800410B0", "data\t4e8:4:4:0.0.4"),
     "add": FUNCTION % ("typedef struct { f32 x, y, z; } V;\nextern char D_800410B0[];\nextern f32 D_80159674[3];",
                        "V v = *(V *)D_800410B0;\n    D_80159674[0] = v.x;")},
    {"title": "a declaration larger than the object", "expect": ("D_80145484", "go on behind the next variable"),
     "add": FUNCTION % ("extern s16 D_80145484[0x100];\nextern s32 D_80159628;", "D_80159628 = D_80145484[i];")},
    {"title": "a use behind the object", "expect": ("D_800484CC", "uses it up to"),
     "add": FUNCTION % ("extern s32 D_800484DC[];\nextern s32 D_80159628;\nextern u8 *D_800484CC[];",
                        "D_80159628 = *D_800484CC[0x40];")},
    {"title": "a name without an address", "expect": ("gNowhere", "no address"),
     "add": FUNCTION % ("extern s32 gNowhere;", "gNowhere = i;")},
    {"title": "addresses that nothing describes", "expect": ("D_801460D0", "does not describe it"),
     "add": FUNCTION % ("extern u8 *D_801460D0[];\nextern s32 D_80159628;", "D_80159628 = *D_801460D0[i];")},
    {"title": "a table without its description", "expect": ("D_80048418", "does not describe it"),
     "tables": lambda t: t.pop("D_80048418")},
    {"title": "a description with the wrong width", "expect": ("rom_800483E8", "says otherwise"),
     "tables": lambda t: t.update({"D_80048418": Arr(2, P(Arr(AUTO, 4)))})},
    {"title": "a description with a row too many", "expect": ("D_80145A10", "rows of 0x4 bytes"),
     "tables": lambda t: t.update({"D_80145A10": Arr(146, F)})},
    {"title": "functions described as data", "expect": ("D_80145A10", "is no address of the game's data"),
     "tables": lambda t: t.update({"D_80145A10": Arr(145, P(ANY))})},
    {"title": "data described as functions", "expect": ("D_80048418", "is not the start of a function"),
     "tables": lambda t: t.update({"D_80048418": Arr(2, F)})},
    {"title": "a description that only a later step of a loop breaks", "expect": ("func_80010314", "says otherwise"),
     "tables": lambda t: t.update({"D_80050330": Arr(2, P([2, 2, 4]))})},
    {"title": "two descriptions of the same data", "expect": ("D_80144B14", "reaches"),
     "tables": lambda t: t.update({"D_80144B34": Arr(16, P(Arr(AUTO, 2)))})},
    {"title": "two objects that overlap", "expect": ("D_80145484", "go on behind the next variable"),
     "sizes": {"D_80145484": (0x40, "a control")}},
    # Names with an overlay's mark (step16/pc_rules.md 3.9). 0x801531B4 lies in overlay 4's BSS, between D_801531B0
    # (one byte) and D_801532B0, where no file of the match names a variable.
    {"title": "a name with its own overlay's mark", "row": ("D_801531B4_ovl4", "801531B4\tovl4.bss\t4\t4\t4\tzero"),
     "add": FUNCTION % ("extern s32 D_801531B4_ovl4;", "D_801531B4_ovl4 = i;")},
    {"title": "a name with its overlay's mark outside that overlay's memory",
     "expect": ("D_80077EC4_ovl4", "its mark names overlay 4"),
     "add": FUNCTION % ("extern s32 D_80077EC4_ovl4;", "D_80077EC4_ovl4 = i;")},
    {"title": "a name with the mark of an overlay the program does not have", "absent": "D_801531B4_ovl3",
     "add": FUNCTION % ("extern s32 D_801531B4_ovl3;", "D_801531B4_ovl3 = i;")},
    {"title": "a marked name beside the plain one", "expect": ("D_801531B0 and D_801531B0_ovl4", "the same address"),
     "add": FUNCTION % ("extern u8 D_801531B0_ovl4;", "D_801531B0_ovl4 = i;")},
]


# The controls of the set "boot" (boot_controls()): an overlay whose row of the overlay table the control makes disagree
# with build.json (its ROM start, in a copy of build.json); a file of the main program that MAIN_VIEWS gives overlay
# 4's view, and a name it uses in overlay 4's BSS; the load address of overlays 2, 3 and 5, where each has a function.
BOOT_ROW_CONTROL = 3
BOOT_VIEW_CONTROL = ("src/main/func_8001A6AC.c", "D_801594D8")
# A file of the main program that MAIN_VIEWS gives overlay 1's view, asked through the Decomp of the configuration with
# overlay 4 alone, as run_configurations() asks: it must not run there (its names in overlay 1's BSS are no variables).
BOOT_VIEW_ONE_CONTROL = "src/main/func_8000ABC8.c"
BOOT_SLOT_CONTROL = 0x80106760
BOOT_CONTROLS = 7


def boot_controls(root: Path, build: dict) -> list:
    """The controls of the paths that only a program with several overlays takes: [(behaved as expected, the title,
    what was found)], BOOT_CONTROLS of them. Each must find the planted mistake, or show the mistake that the tool's
    rule prevents, and name the address or the variable."""
    out = []
    # 1. the overlay table's rows are checked against build.json
    row = OVERLAY_TABLE[0] + 36 * (BOOT_ROW_CONTROL - 1)
    changed = json.loads(json.dumps(build))
    code = next(s for s in changed["segments"] if s.get("overlay") == BOOT_ROW_CONTROL and s["kind"] == "code")
    code["start"] += 4
    try:
        Rom(root, build, tuple(sorted({s["overlay"] for s in build["segments"] if s.get("overlay")})))
        Rom(root, changed, (BOOT_ROW_CONTROL,))
        found = "no problem"
    except Failure as e:
        found = str(e)
    out.append((f"0x{row:08X}" in found and "does not agree" in found,
                f"set boot: overlay {BOOT_ROW_CONTROL}'s ROM start moved in a copy of build.json", found))
    # 2. the memory configurations of the set "boot"
    whole = port_calls.Decomp(root, "boot", False)
    configurations = whole.memory_configurations()
    want = [(1, 2), (1, 3), (1, 5), (4,)]
    out.append((configurations == want, "set boot: the memory configurations are overlay 1 with each of 2, 3 and 5, "
                "and overlay 4 alone", ", ".join(map(str, configurations))))
    # 3. and 4. a file of the main program with a view runs only in the configurations of its view; without MAIN_VIEWS
    # it would be read with overlays 1 and 2, where its name lies in overlay 2's BSS
    file, name = BOOT_VIEW_CONTROL
    part = port_calls.Decomp(root, "boot", False, (1, 2))
    runs = [c for c in want if whole.runs_in(file, c)]
    out.append((runs == [(4,)], f"set boot: {file} (MAIN_VIEWS: overlay 4) runs only beside overlay 4",
                ", ".join(map(str, runs)) or "nowhere"))
    views = part.choices["MAIN_VIEWS"]
    saved = views.pop(file)
    try:
        wrong = part.runs_in(file, (1, 2))
    finally:
        views[file] = saved
    addr = int(name[2:], 16)
    out.append((wrong and Rom(root, build, (1, 2)).section(addr)[0] == "ovl2.bss",
                f"set boot: {file} taken out of MAIN_VIEWS: it is read with overlays 1 and 2, where "
                f"{name} (0x{addr:08X}) lies in overlay 2's BSS", f"read with overlays 1 and 2: {wrong}; "
                f"0x{addr:08X} in {Rom(root, build, (1, 2)).section(addr)[0]}"))
    # 5. one map from addresses to functions per configuration: overlay 1's view in the whole program would name the
    # functions of overlays 2, 3 and 5 at their shared load address; in the configuration with overlay 2, only its own
    every = whole.functions_at(BOOT_SLOT_CONTROL, "overlay 1")
    own = part.functions_at(BOOT_SLOT_CONTROL, "overlay 1")
    out.append((len(every) == 3 and own == [n for n in every if n.endswith("_ovl2")],
                f"set boot: the functions at 0x{BOOT_SLOT_CONTROL:08X} as overlay 1 sees memory: three in the whole "
                "program, overlay 2's alone in the configuration with overlay 2",
                f"{', '.join(every)}; {', '.join(own)}"))
    # 6. merge_rows(): one name with two rows is a problem, and one whose section alone differs is told apart; so are
    # two names that two configurations give one address of memory they share
    one = "D_80150810\t80150810\tovl3.data\t4\t4\t4\tdata\t-\t-"
    shared = "D_801594D8\t801594D8\tovl2.bss\t4\t4\t4\tzero\t-\t-"
    vertices = "D_800F3688\t800F3688\tovl1.data\t40\t40\t10\tdata\t-\t-"
    problems, rows = merge_rows([("a", [(0, "D_80150810", one)]), ("b", [(0, "D_80150810", one)]),
                              ("c", [(0, "D_80150810", one.replace("\t4\t4\t4", "\t8\t8\t4"))]),
                              ("a", [(0, "D_8015A932", one.replace("80150810", "8015A932"))]),
                              ("c", [(0, "D_8015A932",
                                      one.replace("80150810", "8015A932").replace("ovl3", "ovl5"))]),
                              ("a", [(0, "D_801594D8", shared)]),
                              ("c", [(0, "D_801594D8", shared.replace("ovl2", "ovl4"))]),
                              ("a", [(0, "D_800F3688", vertices)]),
                              ("c", [(0, "rom_800F3688", vertices.replace("D_", "rom_"))])])
    merged = list(rows.get("D_801594D8", {}))
    good = len(merged) == 1 and merged[0].split("\t")[2] == "overlays.bss" \
        and len(problems) == 3 and problems[0].startswith("D_800F3688 and rom_800F3688 name the same address") \
        and problems[1].startswith("D_80150810: its row differs") \
        and problems[2].startswith(f"D_8015A932: {SECTION_ONLY}")
    out.append((good, "set boot: rows of two configurations merged: a size that differs, a section that differs, "
                "two names for one address, and D_801594D8 of OVERLAYS_BSS as one row in overlays.bss",
                " | ".join(p.split(": ")[0] + ": " + p.split(": ")[1] for p in problems) or "no problem"))
    # 7. the view of a file of the main program counts the set's overlays, also asked through one configuration's
    # Decomp (as run_configurations() asks)
    match_only = port_calls.Decomp(root, "boot", False, (4,))
    runs = match_only.runs_in(BOOT_VIEW_ONE_CONTROL, (4,))
    out.append((not runs and BOOT_VIEW_ONE_CONTROL in match_only.choices["MAIN_VIEWS"],
                f"set boot: {BOOT_VIEW_ONE_CONTROL} (MAIN_VIEWS: overlay 1) does not run beside overlay 4, asked "
                "through that configuration's Decomp", f"runs there: {runs}"))
    assert len(out) == BOOT_CONTROLS
    return out


# The controls of Data.share() (step 16, review finding F4), with two memory configurations of the match's files that
# share all their memory: one has every file of the match, the other an added file alone. The added file declares
# SHARE_LARGER with more bytes than the match's files (an s32, with 0x10 bytes to the next variable), and uses
# SHARE_INSIDE, a name 4 bytes inside SHARE_HOLDER (the match's files declare it OSContPad[4], 0x18 bytes).
SHARE_LARGER = "D_80077EC0"
SHARE_HOLDER, SHARE_INSIDE = "D_80063350", "D_80063354"
SHARE_CONTROLS = 3


def share_controls(copy: Path, clang: str, facts: list, decomp, tables, first: Data) -> list:
    """[(behaved as expected, the title, what was found)], SHARE_CONTROLS of them."""
    out = []
    source = FUNCTION % (f"extern s32 {SHARE_LARGER}[2];\nextern s32 {SHARE_INSIDE};",
                         f"{SHARE_LARGER}[1] = i;\n    {SHARE_INSIDE} = i;")
    (copy / ADDED).write_text(source, encoding="utf-8")
    more = read_files(clang, copy, [ADDED], 1)
    port_layouts.unreadable(more)
    match = Data(copy, facts, decomp, tables, part=True)
    alone = Data(copy, more, decomp, tables, part=True)
    match_facts, alone_facts = SharedFacts(match), SharedFacts(alone)
    match.share([alone_facts])
    alone.share([match_facts])
    match.finish()
    alone.finish()

    def row(d: Data, name: str) -> str:
        return next((r for r in d.text().splitlines() if r.startswith(name + "\t")), "")

    def size(row_text: str) -> str:
        """The row's N64 size (its fourth column)."""
        return row_text.split("\t")[3] if row_text else "?"

    before, mine, theirs = row(first, SHARE_LARGER), row(match, SHARE_LARGER), row(alone, SHARE_LARGER)
    # 1. the larger declaration of the other configuration's file gives the variable its size in both
    out.append((size(before) == "4" and size(mine) == "8" and mine == theirs,
                f"shared memory: {SHARE_LARGER}, declared larger by the other configuration's file, has the same row "
                "in both", f"alone {size(before)} bytes; shared: {size(mine)} and {size(theirs)} bytes"))
    # 2. merge_rows() then finds no row of it that differs
    problems, _ = merge_rows([("match", match.row_lines()), ("alone", alone.row_lines())])
    differ = [p for p in problems if p.startswith(SHARE_LARGER + ":")]
    out.append((not differ, f"shared memory: merge_rows() gives no problem for {SHARE_LARGER}",
                differ[0] if differ else "no problem"))
    # 3. a name that only the other configuration's file uses ends the variable before it here too
    hit = next((p for p in match.problems if p.startswith(SHARE_HOLDER + ":")), None)
    out.append((hit is not None and not any(p.startswith(SHARE_HOLDER + ":") for p in first.problems),
                f"shared memory: {SHARE_INSIDE}, a name of the other configuration, lies inside {SHARE_HOLDER}",
                hit or "no problem" + "".join(f"; {p}" for p in match.problems[:3])))
    assert len(out) == SHARE_CONTROLS
    return out


def self_test(a) -> int:
    root, bad, start = a.decomp.resolve(), 0, time.monotonic()
    facts, decomp = collect(a, root)
    path = a.tables or root / "tools" / "port_tables.py"
    first = Data(root, facts, decomp, load_tables(path))
    for p in first.problems:
        print(f"port_data: {p}", file=sys.stderr)
    if first.problems:
        raise Failure("the decompilation itself has problems, so the controls would prove nothing")
    text = first.text()

    def result(good: bool, title: str, found: str) -> None:
        nonlocal bad
        bad += not good
        print(f"{'ok' if good else 'FAILED'}: {title}: {found}", flush=True)

    with tempfile.TemporaryDirectory(prefix="port_data_") as folder:
        copy = Path(folder) / "decomp"
        copy.mkdir()
        for name in ("include", "src"):
            shutil.copytree(root / name, copy / name)
        for name in ("asm", "assets", "build.json", "baserom.z64", "docs", "tools"):       # only read
            os.symlink((root / name).resolve(), copy / name)
        same = Data(copy, facts, decomp, load_tables(path)).text() == text
        result(same, "an unchanged copy", "the same table" if same else "another table")
        table = Path(folder) / "game_vars.tsv"
        table.write_text(text, encoding="utf-8", newline="\n")
        current = out_of_date(table, text)
        table.write_text(text.replace("2:2:0.0.2", "4:4:0.0.4", 1), encoding="utf-8", newline="\n")
        result(not current and out_of_date(table, text), "--check with one width changed", "out of date")
        for c in CONTROLS:
            more, tables, sizes = [], load_tables(path), dict(SIZES)
            if "add" in c:
                (copy / ADDED).write_text(c["add"], encoding="utf-8")
                more = read_files(shutil.which(a.clang), copy, [ADDED], 1)
                port_layouts.unreadable(more)
                if any(f["errors"] for f in more):
                    result(False, c["title"], "the control's own file does not compile")
                    continue
            if "tables" in c:
                c["tables"](tables.TABLES)
            SIZES.update(c.get("sizes", {}))
            try:
                d = Data(copy, facts + more, decomp, tables)
            finally:
                SIZES.clear()
                SIZES.update(sizes)
            if "absent" in c:
                name = c["absent"]
                line = next((r for r in d.text().splitlines() if r.startswith(name + "\t")), "")
                result(not line and not d.problems and name in d.elsewhere, c["title"],
                       d.problems[0] if d.problems else line or f"{name}: no row")
            elif "row" in c:
                name, want = c["row"]
                line = next((r for r in d.text().splitlines() if r.startswith(name + "\t")), "")
                result(want in line and not d.problems, c["title"], d.problems[0] if d.problems else line)
            else:
                hit = next((p for p in d.problems if all(x in p for x in c["expect"])), None)
                result(hit is not None, c["title"], hit or "not found" + "".join(f"; {p}" for p in d.problems[:3]))
        # Memory that two configurations share (Data.share())
        for good, title, found in share_controls(copy, shutil.which(a.clang), facts, decomp, load_tables(path), first):
            result(good, title, found)
    # The paths of the set "boot" (several overlays, several memory configurations), without its long run
    for good, title, found in boot_controls(root, decomp.build):
        result(good, title, found)
    # --verify: a table of floats and one of 16-bit values, with their bytes turned round in the copy of the ROM
    quiet = set(verify(first))
    for name, width, want in (("D_8014D1A8", 4, "no usual number"), ("D_80048238", 2, "look swapped")):
        o = next(o for o in first.objects.values() if o.name == name)
        at = next(s for s in first.rom.sections if s[0] == o.section)
        at = at[3] + o.address - at[1]
        whole = first.rom.bytes
        turned = b"".join(whole[i:i + width][::-1] for i in range(at, at + o.size // width * width, width))
        first.rom.bytes = whole[:at] + turned + whole[at + len(turned):]
        hit = next((h for h in verify(first) if h not in quiet and name in h and want in h), None)
        first.rom.bytes = whole
        result(hit is not None, f"--verify with {name}'s bytes turned round", hit or "no hint")
    controls = len(CONTROLS) + 4 + BOOT_CONTROLS + SHARE_CONTROLS
    print(f"port_data self-test: {controls} controls, {plural(bad, 'failure')} "
          f"({time.monotonic() - start:.0f} s)")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
