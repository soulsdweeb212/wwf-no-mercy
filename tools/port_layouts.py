#!/usr/bin/env python3
"""Checks that the PC's code agrees about where the game's data lies: finds the files that read or write a record at
another offset, width or row size than the rest, and the addresses that are cut to 4 bytes, with no compiler message.

On a 64-bit PC an address takes 8 bytes, so every struct that holds one changes its layout. Each game file reads the
game's records through views of its own: a struct here, *(s32 *)(p + 0x2C) there. When only some of them follow a new
layout, the files write and read different memory, and everything compiles. tools/port_check.py compiles one file at a
time and tools/port_calls.py checks the calls between files; this tool checks the memory they share.

How it works:
1. clang reads every listed file twice and prints its syntax tree as JSON: as the N64's compiler sees it, and as the PC
   does (the flags are those of tools/port_calls.py, which this tool imports for them, for the file set and for the
   ROM's data). Only clang's own output is used; the layouts of structs are worked out here.
2. Each function becomes constraints about addresses: where one is made (a variable, a heap block, a word of the ROM's
   data, a table of functions), and where it goes (assignments, arguments, results, fields, copies of structs). Solving
   them for the whole program gives, for every read and write, the objects it can reach and the offset in them. An
   object is a variable, a block of the heap or a local; the arrays of one record in RECORDS are one object, and a step
   from row to row stays at the same offset.
3. A place is named by its N64 offset in both views: the PC's structs are laid out a second time with 4-byte addresses,
   and a struct that the PC declares again takes the offsets of the N64's struct with the same name and fields. So the
   two views agree on which field is meant, and the PC's real offset, width and row size can be compared.
4. Every use of memory in the N64's view is paired with the same one in the PC's (line, name, read or write), and
   judged. A finding is one line: FILE:LINES, the class, the record and field, and what is wrong.
5. For class f, all uses of the PC's view are put side by side, whatever struct, union or cast they go through: where
   each lies in its object, how wide it is, and the steps of the loops and indexes it goes through.

Classes:
  a  two files disagree on the PC about a field's offset or width or about the row size of an object, or a file differs
     from the record's PC type; also a variable that names a place inside records whose PC layout moves
  b  an address goes through fewer than 8 bytes: a narrower field, or a cast. A handle field that is only read and
     written through PTR_TO_SLOT and SLOT_TO_PTR is right with 4
  c  an access outside its object on the PC: past the end of a heap block, a local or a variable as it is declared, or
     into another variable that holds addresses, reached by its distance on the N64; also an 8-byte address stored
     over a neighbour that the code uses
  d  a record that keeps the N64's layout has another offset, width or row size on the PC
  e  a handle field gets an address without PTR_TO_SLOT, or a handle is used as an address without SLOT_TO_PTR, moved by
     arithmetic, or made or resolved twice
  f  the same bytes are read or written in two widths, which gives other bits on a little-endian PC; or a struct has
     bit-fields
  w  (--llp64) a long that a file or a header of the game names: 4 bytes on 64-bit Windows, 8 on Linux, where the
     checks above take it for an address's 8

What it cannot see: docs/port.md, "What this check cannot see".

Usage, from source/ (Python 3.8 or later with only its standard library, and clang; checked with clang 18; it needs the
ROM's data that build.py extracts, asm/data and assets/):
    python3 tools/port_layouts.py --jobs 2                  every finding, and the summary
    python3 tools/port_layouts.py --jobs 2 --quiet          the summary only, with the counts for each record
    python3 tools/port_layouts.py --jobs 2 --record man     one record of RECORDS (repeatable; "other": all the rest)
    python3 tools/port_layouts.py --jobs 2 --only FILE...   only what these files do (all files are still read)
    python3 tools/port_layouts.py --jobs 2 --tsv FILE       every finding as a table too
    python3 tools/port_layouts.py --jobs 2 --allow FILE     FILE lists findings that wait for a later step: the file,
                                                            what ("man +0x310"), the class and a reason, with tabs
    python3 tools/port_layouts.py --jobs 2 --self-test      planted mistakes in a copy, each of which must be found
    python3 tools/port_layouts.py --jobs 2 --set boot       the whole game (tools/port_filelist.py --set boot): each
                                                            memory configuration (overlays loaded together) on its
                                                            own, with a summary for each; about 3 minutes, 1.2 GB
    python3 tools/port_layouts.py --jobs 2 --llp64          also every long the files name, which has 4 bytes on
                                                            64-bit Windows and 8 on Linux (class w)
It writes nothing but the --tsv file, which must lie outside the decompilation or in a folder that git ignores.

Exit status: 0 no finding, apart from those the allow file lists; 1 a finding (--self-test: a control failed); 2 the
tool cannot run (no clang, no ROM data, a file that clang gives no syntax tree for, a fault in this tool).
"""
from __future__ import annotations

import argparse
import bisect
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import time
import traceback
from collections import Counter, defaultdict, deque
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path
from types import SimpleNamespace

sys.dont_write_bytecode = True            # importing the tool beside this one must not write tools/__pycache__
sys.path.insert(0, str(Path(__file__).resolve().parent))
import port_calls                                                                      # noqa: E402
from port_calls import Failure, ignored_by_git, plural                                 # noqa: E402

# ---- The records --------------------------------------------------------------------------------------------------
# The game's records that hold addresses, and how each is laid out on the PC. Two rules:
# - N64_LAYOUT: the record keeps every offset, width and row size of the N64. Its address fields stay 4 bytes wide and
#   hold handles (port.h's PTR_TO_SLOT and SLOT_TO_PTR).
# - PC_LAYOUT: the record has one PC type with real pointers, in include/port.h or include/port_decls.h ("type").
#   The tool works out the N64 layout of that type (4-byte addresses) and so pairs every N64 offset with its PC one.
#   Where neither header has the type yet, it compares the files with each other.
# "sizes" gives a field's size on the N64 where the PC type does not follow it, and "tail" the bytes behind the type's
# last field that the N64's record has and the type leaves out.
# "size" is the record's size on the N64. "arrays" names the variables that hold such records, with their number;
# "names" other names the game's code uses for places among them; "heap" a pointer to a block of them; "listed by" a
# list in the ROM's data of lists of their addresses. "fields" holds the N64 offsets of the address fields, found by
# following the addresses (the summary names an address field that is missing here).
# "arrays" are those of the main program and of the set "match"'s overlay (overlay 4). "overlay arrays" names arrays in
# the memory of another overlay, {overlay number: {variable: number of records}}: they count only in a memory
# configuration that has that overlay loaded, since other overlays put other data at the same addresses. A variable
# there can have its overlay's collision name (D_80150640_ovl2: overlay 5 has another variable at that address).
# The overlay arrays were found by where their addresses go: the main program's node walker and drawers take them as
# their own records (the same pointers reach them and the main program's arrays). Overlay 3's other
# records that hold a node (D_80158360, node at +0x58) and overlay 5's (D_80150810, D_8016CA78 at +8, D_8016CBD0 with
# a SpritePair at +8) have no PC type yet: phase C.
N64_LAYOUT, PC_LAYOUT = "N64 layout, addresses as handles", "PC layout, addresses as pointers"
RECORDS = {
    "man": {
        "size": 0x358, "rule": N64_LAYOUT, "arrays": {"D_80159990": 4},
        "fields": (0xC4, 0x2E4, 0x310, 0x344, 0x348, 0x34C, 0x350, 0x354)},
    "task": {                             # one record: the next variable, D_801590C0, starts where it ends
        "size": 0x40, "rule": N64_LAYOUT, "arrays": {"D_80159080": 1},
        "fields": (0x2C, 0x30, 0x34, 0x38, 0x3C)},
    "brain": {
        "size": 0xB0, "rule": N64_LAYOUT, "arrays": {"D_801596C0": 4},
        "fields": (0x88, 0x8C)},
    "linked": {                           # the 0x30-byte records in overlay 4's data, each with the next one's address
        "size": 0x30, "rule": N64_LAYOUT, "arrays": {}, "listed by": ("D_8014D06C",),
        "fields": (0x2C,)},
    "sprite": {                           # the two text sprites: four s16, then the address of a text slot
        "size": 0xC, "rule": N64_LAYOUT, "arrays": {"D_80153194": 1, "D_801531A4": 1},
        "fields": (0x08,)},
    "node": {
        "size": 0xDC, "rule": PC_LAYOUT, "type": "SceneNode",
        "arrays": {
            "D_80071DA0": 80, "D_800771D0": 12, "D_80077ED0": 8, "D_800785B0": 25, "D_8007A290": 1, "D_8007A3B0": 7,
            "D_8007AB28": 1, "D_8007AC40": 4, "D_8007B080": 6, "D_8007B6E0": 2, "D_8007D7B0": 1, "D_8007E868": 1,
            "D_8007EC60": 61, "D_80082D40": 9, "D_800836D8": 1, "D_80083B78": 1, "D_80084000": 4, "D_80084630": 6,
            "D_80084B58": 3, "D_80088278": 4, "D_80088748": 4, "D_80088F18": 1, "D_80091CC0": 112, "D_80151F00": 1,
            "D_801520B0": 1, "D_801532E0": 5, "D_80153788": 1, "D_80153868": 1, "D_80153A88": 2, "D_80153C40": 2,
            "D_80154668": 4, "D_80154B80": 4, "D_80155198": 4, "D_801555D8": 1, "D_801556F0": 4, "D_80155B50": 4,
            "D_80157D30": 1, "D_80157E48": 1, "D_80157F60": 12, "D_801589C0": 4, "D_80158F18": 1,},
        "overlay arrays": {
            1: {"D_801055C0": 1, "D_80105820": 1, "D_80105900": 1, "D_80105A38": 1, "D_80105B80": 3, "D_80106530": 1},
            2: {"D_801338E0": 1, "D_801339C0": 1, "D_80133AA0": 1},
            3: {"D_80156C60": 1, "D_80156F70": 1, "D_80158028": 1}},
        "fields": (0x00, 0x04, 0x08, 0x0C, 0x10, 0x14)},
    "block": {                            # the work blocks: 900 in one heap block
        "size": 0xB8, "rule": PC_LAYOUT, "type": "WorkBlock", "arrays": {}, "heap": "D_80060B90",
        "fields": (0x04, 0x08, 0x30, 0x34)},
    "frame": {
        "size": 0x8, "rule": PC_LAYOUT, "type": "FrameRecord", "arrays": {"D_80158EB0": 2},
        "fields": (0x00,)},
    "buffer": {                           # the two display-list buffers, each with the task that sends it
        "size": 0x2F58, "rule": PC_LAYOUT, "type": "GfxBuffer", "tail": 0x1C, "arrays": {}, "heap": "D_8005D8E0",
        "fields": (0x2EE0, 0x2EEC, 0x2EF8, 0x2F00, 0x2F08, 0x2F10, 0x2F18, 0x2F1C, 0x2F20, 0x2F28, 0x2F30, 0x2F34)},
    "part": {
        "size": 0x34, "rule": PC_LAYOUT, "type": "ModelPart",
        "arrays": {
            "D_80070D60": 80, "D_80077C20": 12, "D_80079B30": 25, "D_8007A048": 1, "D_8007A080": 8, "D_8007A228": 2,
            "D_8007A370": 1, "D_8007A9B8": 7, "D_8007AC08": 1, "D_8007AFB0": 4, "D_8007B5A8": 6, "D_8007B8A0": 15,
            "D_8007BBB0": 5, "D_8007BCB8": 15, "D_8007BFC8": 4, "D_8007C0A0": 6, "D_8007C1E0": 18, "D_8007C590": 44,
            "D_8007CE90": 44, "D_8007D890": 77, "D_8007E948": 15, "D_800820D0": 61, "D_80083500": 9,
            "D_80083800": 17, "D_80083C98": 16, "D_80084E78": 2, "D_80084EE0": 2, "D_80084F48": 1, "D_80084F80": 2,
            "D_80084FE8": 1, "D_80085020": 1, "D_80085058": 1, "D_80085090": 1, "D_800850C8": 1, "D_80085100": 1,
            "D_80085138": 1, "D_80085170": 1, "D_800851A8": 2, "D_80085210": 1, "D_80085248": 1, "D_80085280": 1,
            "D_800852B8": 1, "D_800852F0": 1, "D_80085328": 1, "D_80085360": 1, "D_80085398": 1, "D_800853D0": 1,
            "D_80085408": 1, "D_80085440": 2, "D_800854A8": 2, "D_80085510": 4, "D_800855E0": 1, "D_80085618": 2,
            "D_80085680": 1, "D_800856B8": 2, "D_80088FF8": 1, "D_800A4050": 112, "D_80153948": 3, "D_801539E8": 3,
            "D_80153E00": 20, "D_80154210": 20, "D_80154AA8": 4, "D_80154F08": 4, "D_80154FD8": 4, "D_801550A8": 4,
            "D_80155508": 4, "D_801556B8": 1, "D_80155A60": 4, "D_80155EC0": 4, "D_80157E10": 1, "D_80157F28": 1,
            "D_80158D30": 4,},
        "overlay arrays": {3: {"D_80156D68": 10, "D_80157050": 78, "D_80158108": 1}},
        "names": ("D_80153914", "D_801539B4"),        # one record before two of the arrays, for indexes from 1
        "fields": (0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28, 0x2C, 0x30)},
    "pair": {
        "size": 0x8, "rule": PC_LAYOUT, "type": "SpritePair",
        "arrays": {
            "D_80088198": 26, "D_80088AB8": 2, "D_80153730": 11, "D_801549D8": 4, "D_801549F8": 2, "D_80154A08": 20,
            "D_80154EF0": 1, "D_80154EF8": 1, "D_80154F00": 1, "D_80155178": 4, "D_80155B30": 4, "D_80157CD0": 12,},
        # overlay 5's twelve pairs, which its files declare as Font or Image (8 bytes each); that they are SpritePairs
        # is inferred from where their addresses go
        "overlay arrays": {5: {
            "D_8016D83C": 1, "D_8016D844": 1, "D_8016D84C": 1, "D_8016D854": 1, "D_8016D85C": 1, "D_8016D864": 1,
            "D_8016D86C": 1, "D_8016D874": 1, "D_8016D87C": 1, "D_8016D884": 1, "D_8016D88C": 1, "D_8016D894": 1}},
        "fields": (0x00, 0x04)},
    "text": {
        "size": 0x1C, "rule": PC_LAYOUT, "type": "TextSlot", "arrays": {}, "heap": "D_80091C84",
        "fields": (0x00, 0x04)},
    "pool": {
        "size": 0x10, "rule": PC_LAYOUT, "type": "ModelPool",
        "arrays": {"D_80070D20": 4, "D_80076578": 1, "D_80088708": 4},
        "fields": (0x00, 0x08)},
    "mesh": {
        "size": 0x10, "rule": PC_LAYOUT, "type": "MeshPart",
        "arrays": {"D_80076920": 20, "D_80076A60": 22, "D_80076BC0": 16, "D_80088678": 4},
        "names": ("D_800768D0",),                       # a row of five before its array, for indexes from 1
        "fields": (0x04, 0x08, 0x0C)},
    "texture": {
        "size": 0x14, "rule": PC_LAYOUT, "type": "TexPart", "arrays": {"D_800767E0": 16, "D_800886B8": 4},
        "fields": (0x08, 0x0C, 0x10)},
    "ring": {
        "size": 0x24, "rule": PC_LAYOUT, "type": "MeshRing", "arrays": {"D_800765A0": 16, "D_800885E8": 4},
        "fields": (0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C, 0x20)},
    "stream": {
        "size": 0xC0, "rule": PC_LAYOUT, "type": "AnimChannel", "arrays": {"D_80069F20": 4},
        "sizes": {"mq": 0x30},            # two of Nintendo's OSMesgQueue, which the PC type holds as pointers only
        "fields": (0x08, 0x0C, 0x8C, 0x90, 0x9C, 0xA4, 0xA8, 0xB4)},
    # Overlay 2's records that hold a node (the opening's scenes): the main program walks and draws the node in them as
    # one of its own, and overlay 2's files read the rest.
    "picture": {                          # a scene's four pictures: the node, then the picture's place and look
        "size": 0xF0, "rule": PC_LAYOUT, "type": "ScenePicture", "arrays": {},
        "overlay arrays": {2: {"D_8015C908": 4}},
        "fields": (0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0xDC)},
    "quad": {                             # 32 quads: the node, then two display lists of their own
        "size": 0x178, "rule": PC_LAYOUT, "type": "SceneQuad", "arrays": {},
        "sizes": {"node": 0xE0},          # the node's 0xDC bytes and 4 unused ones: the N64's lists start at +0xE0
        "overlay arrays": {2: {"D_8014B730": 32}},
        "fields": (0x00, 0x04, 0x08, 0x0C, 0x10, 0x14)},
    "model": {                            # 32 scene models: two addresses, the node at +8, then place and colour
        "size": 0xF4, "rule": PC_LAYOUT, "type": "SceneModel", "arrays": {},
        "overlay arrays": {2: {"D_80150640_ovl2": 32}},
        "fields": (0x00, 0x04, 0x08, 0x0C, 0x10, 0x14, 0x18, 0x1C)},
}
# ---- end of the records -------------------------------------------------------------------------------------------

# ---------------------------------------------------------------------------------------------------------------------
# C types as clang prints them, and the layout of structs.
# ---------------------------------------------------------------------------------------------------------------------
# A type is a tuple: ("p", pointee), ("a", count or None, element), ("f", result), ("i", bytes), ("d", bytes of a
# float), ("r", id of a record's definition), ("v",), ("?",).
_QUALIFIER = re.compile(r"\b(?:const|volatile|restrict|__restrict|_Atomic|extern|static|register)\b")
_SCALARS = {"char": 1, "signed char": 1, "unsigned char": 1, "_Bool": 1, "bool": 1, "short": 2, "unsigned short": 2,
            "int": 4, "unsigned int": 4, "long long": 8, "unsigned long long": 8}
_FLOATS = {"float": 4, "double": 8, "long double": 8}
_DECLARATOR = re.compile(r"^(.*?)\((\*[^()]*)\)(.*)$")
_UNNAMED = re.compile(r"\((?:unnamed|anonymous)[^()]* at ([^()]*)\)")      # a struct without a name: where it stands
_DIMENSIONS = re.compile(r"^(.*?)((?:\[\d*\])+)$")


FIXED_SIZES = {(r["type"], field): size for r in RECORDS.values() for field, size in r.get("sizes", {}).items()}

# A variable's name: D_ and its N64 address, and for some an overlay's collision name, _ovl and the overlay's number
_ARRAY_NAME = re.compile(r"D_(8[0-9A-F]{7})(?:_ovl\d)?$")


def address_of(symbol: str) -> int:
    """The N64 address in a variable's name: D_80150640 and D_80150640_ovl2 both give 0x80150640."""
    return int(_ARRAY_NAME.match(symbol).group(1), 16)


def all_arrays(record: dict) -> dict:
    """{variable: number of records} of a record: its arrays and those of every overlay, whichever is loaded."""
    found = dict(record["arrays"])
    for arrays in record.get("overlay arrays", {}).values():
        found.update(arrays)
    return found


class Types:
    """The types of one file. word is the size of an address: 4 or 8."""

    def __init__(self, word: int):
        self.word = word
        self.typedefs: dict = {}          # name -> type as clang prints it
        self.names: dict = {}             # "struct X", "X" (a typedef of an unnamed struct) -> record id
        self.records: dict = {}           # id -> (tag, name, [(field id, field name, printed type, bit width)])
        self.parsed: dict = {}
        self.laid: dict = {}
        self.field_of: dict = {}          # field id -> record id
        self.called: dict = {}            # record id -> its typedef's name or its tag

    def parse(self, text: str | None) -> tuple:
        if not text:
            return ("?",)
        known = self.parsed.get(text)
        if known is None:
            known = self.parsed[text] = self._parse(" ".join(_QUALIFIER.sub(" ", text).split()))
        return known

    def _parse(self, t: str) -> tuple:
        if t.endswith("]") and "(*" not in t:
            m = _DIMENSIONS.match(t)
            element = self.parse(m.group(1))
            for size in reversed(re.findall(r"\[(\d*)\]", m.group(2))):
                element = ("a", int(size) if size else None, element)
            return element
        if t in self.names:
            return ("r", self.names[t])
        unnamed = _UNNAMED.search(t)
        if unnamed and t.endswith(unnamed.group(0)):
            rid = self.names.get(unnamed.group(1))
            return ("r", rid) if rid else ("i", 4) if t.startswith("enum") else ("?",)
        m = _DECLARATOR.match(_UNNAMED.sub("", t)) if unnamed else _DECLARATOR.match(t)
        if m:
            base, inner, rest = m.group(1).strip(), m.group(2), m.group(3).strip()
            if rest.startswith("("):
                made = ("f", self.parse(base))
            else:
                made = self.parse(base + rest) if rest else self.parse(base)
            for ch in re.findall(r"\*|\[\d*\]", inner):
                if ch == "*":
                    made = ("p", made)
            for size in reversed(re.findall(r"\[(\d*)\]", inner)):
                made = ("a", int(size) if size else None, made)
            return made
        if t.endswith("*"):
            return ("p", self.parse(t[:-1].strip()))
        if t.endswith(")") and not unnamed:
            return ("f", self.parse(t[:t.index("(")].strip()))
        if t in _SCALARS:
            return ("i", _SCALARS[t])
        if t in _FLOATS:
            return ("d", _FLOATS[t])
        if t in ("long", "unsigned long", "__intptr_t", "__uintptr_t"):
            return ("i", self.word)
        if t == "void":
            return ("v",)
        if t.startswith("enum "):
            return ("i", 4)
        if t in self.typedefs and self.typedefs[t] != t:
            return self.parse(self.typedefs[t])
        return ("?",)

    def size(self, t: tuple) -> int | None:
        return self.size_align(t)[0]

    def size_align(self, t: tuple) -> tuple:
        k = t[0]
        if k == "p":
            return self.word, self.word
        if k in ("i", "d"):
            return t[1], t[1]
        if k == "a":
            s, a = self.size_align(t[2])
            return (None if s is None or t[1] is None else s * t[1]), a
        if k == "r":
            laid = self.layout(t[1])
            return (laid[0], laid[1]) if laid else (None, 1)
        return None, 1

    def layout(self, rid: str) -> tuple | None:
        """(size, alignment, {field id: (offset, type, size)}) of a struct or union, as both ABIs lay it out."""
        if rid in self.laid:
            return self.laid[rid]
        record = self.records.get(rid)
        if record is None:
            return None
        self.laid[rid] = None
        union = record[0] == "union"
        at = end = 0
        align, fields, bit = 1, {}, None       # bit: (start of the storage unit, its size, bits used)
        for fid, field, text, bits in record[2]:
            t = self.parse(text)
            size, a = self.size_align(t)
            if size is None:
                size = 0                       # a last member without a size
            if self.word == 4:
                size = FIXED_SIZES.get((self.called.get(rid), field), size)
            if bits is not None:
                if bits == 0:
                    at, bit = (at + a - 1) // a * a, None
                    continue
                pos = at * 8 if bit is None else bit
                if pos // (size * 8) != (pos + bits - 1) // (size * 8):
                    pos = (pos + size * 8 - 1) // (size * 8) * size * 8
                offset = pos // (size * 8) * size
                bit = pos + bits
                at = (bit + 7) // 8
            else:
                bit = None
                offset = 0 if union else (at + a - 1) // a * a
                at = offset + size
            fields[fid] = (0 if union else offset, t, size)
            end = max(end, at)
            align = max(align, a)
            if union:
                at, bit = 0, None
        total = (end + align - 1) // align * align
        self.laid[rid] = (total, align, fields)
        return self.laid[rid]

    def leaves(self, t: tuple, base: int = 0, name: str = "", limit: int = 4000) -> list:
        """[(offset, size, name, is an address)] of every scalar inside a type."""
        if t[0] == "a":
            size = self.size(t[2])
            out = []
            for i in range(min(t[1] or 0, limit)):
                out += self.leaves(t[2], base + i * (size or 0), f"{name}[{i}]", limit)
            return out
        if t[0] == "r":
            laid = self.layout(t[1])
            out = []
            for fid, fname, _, _ in self.records[t[1]][2] if laid else ():
                if fid in laid[2]:
                    offset, ft, _ = laid[2][fid]
                    out += self.leaves(ft, base + offset, f"{name}.{fname}".lstrip("."), limit)
            return out
        return [(base, self.size(t) or 0, name, t[0] == "p")]

    def field_offsets(self) -> dict:
        """{(struct, field): offset} of every struct with a name."""
        out, twice = {}, set()
        for rid, (_, _, fields) in self.records.items():
            laid, name = self.layout(rid), self.called.get(rid)
            for fid, field, _, _ in fields if laid and name else ():
                if fid in laid[2]:
                    key = (name, field)
                    if out.get(key, laid[2][fid][0]) != laid[2][fid][0]:
                        twice.add(key)
                    out[key] = laid[2][fid][0]
        return {k: v for k, v in out.items() if k not in twice}

    # -- Reading the declarations of clang's syntax tree.
    def declare(self, node: dict) -> None:
        kind = node.get("kind")
        if kind == "TypedefDecl":
            name = node.get("name")
            q = node.get("type") or {}
            self.typedefs[name] = q.get("desugaredQualType") or q.get("qualType", "")
            self.parsed.pop(name, None)
            stack = list(node.get("inner") or ())
            while stack:
                n = stack.pop()
                decl = n.get("ownedTagDecl") or n.get("decl") or {}
                if n.get("kind") in ("PointerType", "ParenType", "FunctionProtoType", "ConstantArrayType"):
                    break
                if decl.get("kind") == "RecordDecl":
                    self.called[decl.get("id")] = name
                    if not decl.get("name"):
                        for key in (name, "struct " + name, "union " + name, q.get("qualType")):
                            if key:
                                self._name(key, decl.get("id"))
                    break
                stack.extend(n.get("inner") or ())
        elif kind == "RecordDecl":
            self._record(node)

    def _name(self, key: str, rid: str) -> None:
        key = " ".join(_QUALIFIER.sub(" ", key).split())
        if self.names.get(key) != rid:
            self.names[key] = rid
            self.parsed.clear()

    def _record(self, node: dict) -> None:
        if not node.get("completeDefinition"):
            return
        rid, fields, unnamed = node.get("id"), [], None
        for c in node.get("inner") or ():
            kind = c.get("kind")
            if kind == "RecordDecl":
                self._record(c)
                unnamed = None if c.get("name") else c.get("id")
            elif kind == "FieldDecl":
                text = (c.get("type") or {}).get("qualType", "")
                m = _UNNAMED.search(text)
                if unnamed and m:
                    self._name(m.group(1), unnamed)
                bits = None
                if c.get("isBitfield"):
                    bits = int(next((n.get("value") for n in c.get("inner") or () if "value" in n), 1))
                fields.append((c.get("id"), c.get("name", ""), (c.get("type") or {}).get("desugaredQualType") or text,
                               bits))
                self.field_of[c.get("id")] = rid
        self.records[rid] = (node.get("tagUsed", "struct"), node.get("name"), fields)
        self.called.setdefault(rid, node.get("name"))
        if node.get("name"):
            self._name(f"{node.get('tagUsed', 'struct')} {node.get('name')}", rid)
            self.laid.clear()


# ---------------------------------------------------------------------------------------------------------------------
# One file: what its code does with addresses, as constraints that the whole program's solver joins.
# ---------------------------------------------------------------------------------------------------------------------
WRAPPERS = ("ParenExpr", "ImplicitCastExpr", "CStyleCastExpr", "ConstantExpr", "FullExpr", "ExprWithCleanups")
COPIES = {"bcopy": (1, 0, 2), "port_bcopy": (1, 0, 2), "memcpy": (0, 1, 2), "memmove": (0, 1, 2),
          "__builtin_memcpy": (0, 1, 2), "__builtin_memmove": (0, 1, 2)}
CLEARS = {"bzero": (0, 1), "port_bzero": (0, 1), "memset": (0, 2), "__builtin_memset": (0, 2)}
LARGEST_COPY = 0x200      # a longer copy moves a texture, a palette or text, not records with addresses
# port.h's READ_BE and WRITE_BE macros: the data behind their argument keeps the N64's byte order on the PC.
BIG_ENDIAN = {"port_be16": (2, "r"), "port_be32": (4, "r"), "port_be64": (8, "r"), "port_write_be16": (2, "w"),
              "port_write_be32": (4, "w")}
HEAP, FREE = "func_800007D4", "func_8000093C"     # their own code links the heap's blocks, and is not followed


def children(node: dict) -> list:
    return [c for c in node.get("inner") or () if isinstance(c, dict) and c.get("kind")]


def bare(node: dict) -> dict:
    """An expression without its parentheses and casts."""
    while node.get("kind") in WRAPPERS:
        inner = children(node)
        if not inner:
            break
        node = inner[-1]
    return node


class Value:
    """What an expression is: the solver's node of its value (None: no address can be in it), its literal part, and
    how far it has moved from where it started: known bytes, and bytes for each step of a variable (a loop counter).
    strides are the arrays that the address was stepped through: numbers of entries in out["strides"]."""
    __slots__ = ("node", "literal", "moved", "steps", "strides")

    def __init__(self, node=None, literal=0, moved=0, steps=None, strides=()):
        self.node, self.literal, self.moved, self.steps = node, literal, moved, steps or {}
        self.strides = strides


class Reader:
    """Turns the functions of one file into constraints. The result (self.out) holds only plain tuples, so that a
    worker process can hand it back."""

    def __init__(self, rel: str, source: bytes, word: int, n64_fields: dict | None = None):
        self.rel = rel
        self.lines = [0] + [m.end() for m in re.finditer(rb"\n", source)]
        self.types = Types(word)          # the types as this view lays them out
        self.flat = Types(4)              # the same with the N64's 4-byte addresses: both views name a place by its
                                          # N64 offset, so that two files with different PC layouts stay comparable
        self.word = word
        # {(struct, field): offset} of the file's N64 view. A struct that the PC declares again with the same name is
        # a view of the same record, and its padding can be written for the PC (u8 pad[offsetof(ModelPart, vtx) - 7]).
        self.n64_fields = n64_fields or {}
        self.count = 0
        self.function = None
        self.result = None
        self.env: dict = {}
        self.shift: dict = {}             # node -> its offset from the last variable or load: (N64's, this view's)
        self.locals: dict = {}            # id of a local variable or parameter -> its object
        self.recent: dict = {}            # a field's path in the code -> the node just stored there
        self.statics: set = set()
        self.names: Counter = Counter()
        self.heap = 0
        self.line = 0
        self.walked = defaultdict(set)    # id of a local pointer that the code moves -> its entries in out["strides"]
        self.pending: list = []           # places where a variable is added to an address: (node, steps, line, text)
        self.out = {"file": rel, "start": [], "copy": [], "add": [], "load": [], "store": [], "blocks": [],
                    "slots": [], "sites": [], "rows": [], "calls": [], "pointers": [], "functions": {},
                    "externs": {}, "cells": [], "sizes": {}, "cuts": [], "uses": set(), "unread": 0,
                    "strides": [], "big": [], "scalars": [], "moves": []}

    # -- Small helpers.
    def new(self) -> int:
        self.count += 1
        return self.count - 1

    def at(self, place: tuple, offset: int = 0) -> int:
        n = self.new()
        self.out["start"].append((n, place, offset))
        return n

    def type(self, node: dict) -> tuple:
        q = node.get("type") or {}
        t = self.types.parse(q.get("desugaredQualType") or q.get("qualType"))
        return t if t != ("?",) else self.types.parse(q.get("qualType"))

    def size(self, t: tuple) -> int:
        return self.types.size(t) or 0

    def where(self, node: dict) -> None:
        loc = (node.get("range") or {}).get("begin") or {}
        loc = loc.get("expansionLoc", loc)
        if "offset" in loc and "includedFrom" not in loc:
            self.line = bisect.bisect_right(self.lines, loc["offset"])

    def rowlike(self, t: tuple) -> bool:
        """Whether stepping over values of this type moves from record to record."""
        while t[0] == "a":
            t = t[2]
        return t[0] == "r"

    def constant(self, node: dict) -> int | None:
        k = node.get("kind")
        if k in ("IntegerLiteral", "CharacterLiteral"):
            return int(node["value"])
        if k == "ConstantExpr" and "value" in node:
            try:
                return int(node["value"])
            except ValueError:
                return None
        inner = children(node)
        if k in WRAPPERS:
            if node.get("castKind") in ("IntegralToFloating", "FloatingCast"):
                return None
            return self.constant(inner[-1]) if inner else None
        if k == "UnaryExprOrTypeTraitExpr" and node.get("name") == "sizeof":
            t = self.types.parse(node["argType"].get("desugaredQualType") or node["argType"]["qualType"]) \
                if "argType" in node else (self.type(inner[0]) if inner else ("?",))
            return self.types.size(t)
        if k == "UnaryOperator" and inner:
            v = self.constant(inner[0])
            return None if v is None else {"-": -v, "~": ~v, "+": v, "!": int(not v)}.get(node.get("opcode"))
        if k == "BinaryOperator" and len(inner) == 2:
            a, b = self.constant(inner[0]), self.constant(inner[1])
            if a is None or b is None:
                return None
            op = node.get("opcode")
            if op in ("/", "%"):
                return None if b == 0 else (int(a / b) if op == "/" else a - int(a / b) * b)
            if op in ("<<", ">>"):
                return None if not 0 <= b < 64 else (a << b if op == "<<" else a >> b)
            return {"+": a + b, "-": a - b, "*": a * b, "&": a & b, "|": a | b, "^": a ^ b}.get(op)
        return None

    def declare(self, node: dict) -> None:
        self.types.declare(node)
        self.flat.declare(node)

    # -- Constraints.
    def add(self, node: int | None, amount: int, here: int | None = None) -> int | None:
        """A place `amount` bytes further on the N64, and `here` bytes in this view."""
        if node is None:
            return None
        n = self.new()
        self.out["add" if amount else "copy"].append((node, n, amount) if amount else (node, n))
        a, b = self.shift.get(node, (0, 0))
        self.shift[n] = (a + amount, b + (amount if here is None else here))
        return n

    def flow(self, a: int | None, b: int | None) -> None:
        if a is not None and b is not None:
            self.out["copy"].append((a, b))

    def load(self, address: int) -> int:
        n = self.new()
        self.out["load"].append((address, n))
        return n

    def site(self, address: Value, name: str, width: int, kind: str, rw: str, value=None) -> None:
        """One use of memory. Its last entries are the steps of the variables, which the loops around it resolve, and
        the arrays it was stepped through."""
        if address.node is not None:
            self.out["sites"].append([address.node, self.line, name, width, kind, rw, self.function,
                                      *self.shift.get(address.node, (0, 0)), address.moved, value, address.steps,
                                      address.strides])

    def stride(self, node: int | None, size: int, limit: int = 0, variable: str | None = None) -> tuple:
        """The code steps through memory from node by size bytes (the N64's), up to limit if the array's size is
        known. variable is the loop counter whose steps are counted as one so far."""
        if node is None or not size:
            return ()
        self.out["strides"].append([node, abs(size), limit, variable])
        return (len(self.out["strides"]) - 1,)

    def row(self, node: int | None, size: int, how: str) -> None:
        if node is not None and abs(size) >= 4:
            self.out["rows"].append((node, self.line, how, abs(size)))

    def stepped(self, base: Value, by: Value, scale: int, how: str, flat: int = 0, limit: int = 0) -> tuple:
        """base + by, where by holds variables: the sizes of the rows it can step over. flat is scale on the N64, and
        limit the N64's size of the array at base (0: not known). Returns the strides."""
        flat, strides = flat or scale, ()
        if by.node is not None and not by.steps and by.node != base.node:
            strides += self.stride(base.node, flat, limit)
        for v, per in by.steps.items():
            if len(by.steps) == 1 or not self.env.get(v, (0, None))[1]:     # (i = n * 42 steps as n does)
                strides += self.stride(base.node, per * flat, limit, v)
        if by.node is not None and not by.steps and by.node != base.node and abs(scale) >= 4:
            self.row(base.node, scale, how)            # an index that is read from memory, or a function's result
        for v, per in by.steps.items():
            if abs(per * scale) >= 4:
                self.row(base.node, per * scale, how)
            if base.node is not None and v is not None:
                self.pending.append((base.node, v, per * scale, self.line, how))
        return strides

    @staticmethod
    def join(a: dict, b: dict, scale: int = 1) -> dict:
        out = dict(a)
        for k, v in b.items():
            out[k] = out.get(k, 0) + v * scale
        return out

    # -- Variables.
    def place(self, ref: dict) -> tuple | None:
        """("F", name), ("local", object) or ("global", name) of a DeclRefExpr."""
        decl = ref.get("referencedDecl") or {}
        kind, name = decl.get("kind"), decl.get("name")
        if kind == "FunctionDecl":
            return ("F", name)
        if kind == "EnumConstantDecl" or kind is None:
            return None
        if decl.get("id") in self.locals:
            return ("local", self.locals[decl["id"]])
        return ("global", name)

    def function_object(self, name: str) -> tuple:
        return ("F", name, self.rel if name in self.statics else "")

    # -- Addresses of lvalues, and values.
    def address(self, e: dict) -> Value:
        k = e.get("kind")
        inner = children(e)
        if k == "DeclRefExpr":
            p = self.place(e)
            if p is None:
                return Value()
            if p[0] == "F":
                return Value(self.at(self.function_object(p[1])))
            if p[0] == "global":
                self.out["uses"].add(p[1])
                return Value(self.at(("g", p[1])))
            return Value(self.at(p[1]))
        if k in ("ParenExpr", "ImplicitCastExpr", "ConstantExpr"):
            return self.address(inner[-1]) if inner else Value()
        if k == "UnaryOperator" and e.get("opcode") == "*":
            return self.value(inner[0])
        if k == "UnaryOperator" and e.get("opcode") == "__extension__":
            return self.address(inner[0])
        if k == "ArraySubscriptExpr" and len(inner) == 2:
            base, index = inner
            if self.type(base)[0] not in ("p", "a"):
                base, index = index, base
            return self.offset(self.value(base), self.value(index), self.type(e), 1, "[]", self.extent(base))
        if k == "MemberExpr" and inner:
            base = self.value(inner[0]) if e.get("isArrow") else self.address(inner[0])
            fid = e.get("referencedMemberDecl")
            laid, flat = (t.layout(t.field_of.get(fid)) for t in (self.types, self.flat))
            if laid is None or fid not in laid[2]:
                return Value()
            there = self.n64_fields.get((self.struct_name(fid), e.get("name")), flat[2][fid][0])
            return Value(self.add(base.node, there, laid[2][fid][0]), 0, base.moved, base.steps, base.strides)
        return self.value(e)

    def extent(self, base: dict) -> int:
        """The N64's size of the array that an expression is (0: no array, or one without a size)."""
        while base.get("kind") in ("ParenExpr", "ImplicitCastExpr") and children(base):
            base = children(base)[-1]
        t = self.type(base)
        return (self.flat.size(t) or 0) if t[0] == "a" and t[1] else 0

    def struct_name(self, fid: str) -> str:
        """The name of the struct that a field is in: its tag, or its typedef's name."""
        rid = self.types.field_of.get(fid)
        return self.types.called.get(rid) or ""

    def offset(self, base: Value, by: Value, element: tuple, sign: int, how: str, limit: int = 0) -> Value:
        """base moved by a number of elements."""
        size = self.size(element) if element[0] not in ("v", "f") else 1
        scale = sign * size
        steps = self.join(base.steps, by.steps, scale)
        flat = (self.flat.size(element) or 0) if element[0] not in ("v", "f") else 1
        if self.rowlike(element):
            if by.literal:
                self.row(base.node, size, how)
            node, moved = self.add(base.node, 0), base.moved + (by.literal + by.moved) * scale
        else:
            node = self.add(base.node, by.literal * sign * flat, by.literal * scale)
            moved = base.moved + by.moved * scale
        strides = self.stepped(base, by, scale, how, sign * flat, limit)
        return Value(node, base.literal, moved, steps, base.strides + strides)

    def name(self, e: dict) -> str:
        e = bare(e)
        if e.get("kind") == "MemberExpr":
            return e.get("name", "")
        if e.get("kind") == "DeclRefExpr":
            return (e.get("referencedDecl") or {}).get("name", "")
        inner = children(e)
        return self.name(inner[0]) if inner else ""

    def is_local(self, e: dict) -> str | None:
        """The id of a plain local variable."""
        e = bare(e)
        if e.get("kind") == "DeclRefExpr":
            decl = e.get("referencedDecl") or {}
            if decl.get("id") in self.locals:
                return decl["id"]
        return None

    def path(self, e: dict) -> tuple | None:
        """A field as the code spells it (e->f10), to recognise the same one a line later."""
        e = bare(e)
        inner = children(e)
        if e.get("kind") == "DeclRefExpr":
            return ((e.get("referencedDecl") or {}).get("id"),)
        if e.get("kind") == "MemberExpr" and inner:
            rest = self.path(inner[0])
            return rest + (e.get("name"),) if rest else None
        return None

    def read(self, e: dict) -> Value:
        """The value of an lvalue."""
        t = self.type(e)
        address = self.address(e)
        kept = self.recent.get(self.path(e)) if self.recent and t[0] == "p" else None
        if kept is not None:
            self.site(address, self.name(e), self.size(t), t[0], "r")
            return Value(kept)
        if t[0] in ("a", "r", "f") or address.node is None:
            return address
        local = self.is_local(e) if bare(e).get("kind") == "DeclRefExpr" else None
        if local is None:
            self.site(address, self.name(e), self.size(t), t[0], "r")
        v = Value(self.load(address.node))
        if t[0] == "i" and self.size(t) < 4 and local is None:
            return Value(None, 0, 0, {None: 1})        # a small number: no address, but an index that can change
        if local is not None:
            known = self.env.get(local)
            v.moved, v.steps = (known[0], self.join(known[1], {local: 1})) if known else (0, {local: 1})
        return v

    def value(self, e: dict) -> Value:
        k = e.get("kind")
        inner = children(e)
        if k in ("DeclRefExpr", "MemberExpr", "ArraySubscriptExpr"):
            return self.read(e)
        if k in WRAPPERS:
            if not inner:
                return Value()
            return self.cast(e, inner[-1])
        c = self.constant(e)
        if c is not None:
            return Value(None, c)
        if k == "UnaryOperator":
            return self.unary(e, inner)
        if k == "BinaryOperator" and len(inner) == 2:
            return self.binary(e, *inner)
        if k == "CompoundAssignOperator" and len(inner) == 2:
            return self.compound(e, *inner)
        if k == "ConditionalOperator" and len(inner) == 3:
            self.value(inner[0])
            a, b = self.value(inner[1]), self.value(inner[2])
            if a.node is None and b.node is None:
                return Value()
            n = self.new()
            self.flow(a.node, n)
            self.flow(b.node, n)
            return Value(n)
        if k == "CallExpr":
            return self.call(e, inner)
        if k == "StmtExpr":
            last = Value()
            for c in inner:
                for s in children(c) if c.get("kind") == "CompoundStmt" else [c]:
                    last = self.statement(s) or Value()
            return last
        if k == "CompoundLiteralExpr" or k == "InitListExpr":
            for c in inner:
                self.value(c)
            return Value()
        for c in inner:
            self.value(c)
        return Value()

    def cast(self, e: dict, x: dict) -> Value:
        to, source = self.type(e), self.type(x)
        kind = e.get("castKind")
        if kind in ("ArrayToPointerDecay", "FunctionToPointerDecay"):
            if bare(x).get("kind") == "StringLiteral":
                place = self.local("a text")
                self.out["scalars"].append((place, 0, 1, "a text", self.line))
                return Value(self.at(place))
            return self.address(x)
        c = self.constant(e)
        if c is not None:
            return Value(None, c)
        v = self.address(x) if kind == "LValueToRValue" and to[0] in ("a", "r") else self.value(x)
        if to[0] == "d" or source[0] == "d":
            return Value()
        size = self.size(to)
        if to[0] == "i" and size < self.word and v.node is not None:
            if source[0] in ("p", "a", "f") or self.size(source) > size:
                self.out["cuts"].append((v.node, self.line, size, self.function))
            if size < 4:
                return Value(None, v.literal, v.moved, v.steps)
        return v

    def unary(self, e: dict, inner: list) -> Value:
        op, x = e.get("opcode"), inner[0]
        if op == "*":
            return self.read(e)
        if op == "&":
            return self.address(x)
        if op in ("++", "--"):
            self.recent = {}
            sign = 1 if op == "++" else -1
            t = self.type(x)
            size = (self.size(t[1]) or 1) if t[0] == "p" else 1
            old = self.value(x)
            local = self.is_local(x)
            if t[0] == "p":
                self.row(old.node, size, "++")
                self.walk(local, self.stride(old.node, self.flat.size(t[1]) or 1))
            if local is None:
                a = self.address(x)
                self.site(a, self.name(x), self.size(t), t[0], "w")
                return old
            known = self.env.get(local, (0, {}))
            self.env[local] = (known[0] + sign * size, known[1])
            if not e.get("isPostfix"):
                return Value(old.node, old.literal, old.moved + sign * size, old.steps, old.strides)
            return old
        v = self.value(x)
        if op == "-" and v.steps:
            return Value(None, -v.literal, -v.moved, {k: -s for k, s in v.steps.items()})
        return v if op in ("+", "__extension__") else Value()

    def binary(self, e: dict, a: dict, b: dict) -> Value:
        op = e.get("opcode")
        if op == "=":
            return self.assign(a, b)
        if op == ",":
            self.value(a)
            return self.value(b)
        va, vb = self.value(a), self.value(b)
        ta, tb = self.type(a), self.type(b)
        if op in ("+", "-"):
            sign = 1 if op == "+" else -1
            if ta[0] == "p" and tb[0] == "p":
                return Value()
            if ta[0] == "p":
                return self.offset(va, vb, ta[1], sign, "+", self.extent(a))
            if tb[0] == "p":
                return self.offset(vb, va, tb[1], 1, "+", self.extent(b))
            n, strides = None, va.strides + vb.strides
            if va.node is not None or (vb.node is not None and op == "+"):
                n = self.new()
                self.flow(self.add(va.node, sign * vb.literal), n)
                if op == "+":
                    self.flow(self.add(vb.node, va.literal), n)
                first = va if va.node is not None and (vb.node is None or not va.steps or vb.steps) else vb
                more = sign * vb.literal if first is va else va.literal
                at = self.shift.get(first.node, (0, 0))
                self.shift[n] = (at[0] + more, at[1] + more)
                strides += self.stepped(va, vb, 1, "+")
                if op == "+":
                    strides += self.stepped(vb, va, 1, "+")
            return Value(n, va.literal + sign * vb.literal, va.moved + sign * vb.moved,
                         self.join(va.steps, vb.steps, sign), strides)
        if op in ("*", "<<"):
            for x, y in ((va, self.constant(b)), (vb, self.constant(a) if op == "*" else None)):
                if y is not None and (op == "*" or 0 <= y < 32):
                    f = y if op == "*" else 1 << y
                    steps = {k: s * f for k, s in x.steps.items()} or {None: f}
                    return Value(None, x.literal * f, x.moved * f, steps)
            return Value()
        if op in ("&", "|"):
            n, mask = None, self.constant(b)
            if op == "&" and mask is not None and 0 <= mask < 0x1000000:
                return Value(None, 0, 0, {None: 1})        # only low bits are left: a number
            if va.node is not None:
                n = self.add(va.node, 0)
                if op == "|" and vb.node is not None:
                    self.flow(vb.node, n)
            return Value(n)
        return Value()

    def compound(self, e: dict, a: dict, b: dict) -> Value:
        op, t = e.get("opcode"), self.type(a)
        self.recent = {}
        local = self.is_local(a)
        by = self.value(b)
        old = self.value(a)
        sign = -1 if op == "-=" else 1
        if op in ("+=", "-="):
            size = (self.size(t[1]) or 1) if t[0] == "p" else 1
            flat = (self.flat.size(t[1]) or 1) if t[0] == "p" else 1
            if not by.steps:
                self.row(old.node, (by.literal + by.moved) * size, "+=")
                self.walk(local, self.stride(old.node, (by.literal + by.moved) * flat))
            else:
                self.walk(local, self.stepped(old, by, size, "+=", flat))
            if local is not None and not by.steps and local in self.env:
                known = self.env[local]
                self.env[local] = (known[0] + sign * size * (by.literal + by.moved), known[1])
            elif local is not None:
                if by.node is not None and t[0] != "p":
                    self.out["store"].append((self.address(a).node, by.node))
                self.env.pop(local, None)
        elif local is not None:
            self.env.pop(local, None)
        if local is None:
            address = self.address(a)
            self.site(address, self.name(a), self.size(t), t[0], "w")
            if op == "+=" and t[0] != "p" and by.node is not None and address.node is not None:
                self.out["store"].append((address.node, by.node))
        return Value(old.node)

    def walk(self, local: str | None, strides: tuple) -> None:
        if local is not None:
            self.walked[local].update(strides)

    def taken(self, v: Value, e: dict) -> None:
        """An address that the code keeps or passes on: a place inside a record is a use of its layout."""
        if v.node is not None and self.shift.get(v.node, (0, 0))[0] > 0:
            self.site(Value(v.node), self.name(e), 0, "p", "a")

    def assign(self, a: dict, b: dict) -> Value:
        t = self.type(a)
        if t[0] == "r":
            to, source = self.address(a), self.value(b)
            if to.node is not None and source.node is not None:
                self.out["blocks"].append((to.node, source.node, self.flat.size(t) or 0))
                self.out["moves"].append((to.node, source.node, self.flat.size(t) or 0, self.line))
            return to
        v = self.value(b)
        local = self.is_local(a) if bare(a).get("kind") == "DeclRefExpr" else None
        address = self.address(a)
        if address.node is None:
            return v
        if local is None:
            self.site(address, self.name(a), self.size(t), t[0], "w", (v.node, self.constant(b)))
        self.taken(v, b)
        path = self.path(a)
        if path:                          # a later store can change a field that another path names
            self.recent = {k: n for k, n in self.recent.items()
                           if k[-1] != path[-1] and (len(path) > 1 or k[0] != path[0])}
            if len(path) > 1 and v.node is not None and t[0] == "p":
                self.recent[path] = v.node
        if local is not None:
            if v.steps.get(local) == 1 and v.node is not None:      # p = p + c: a step, not a new address
                size = v.literal if t[0] != "p" else self.shift.get(v.node, (0, 0))[1]
                self.row(v.node, size, "p = p +")
                self.walk(local, self.stride(v.node, v.literal if t[0] != "p" else self.shift.get(v.node, (0, 0))[0]))
                rest = {k: s for k, s in v.steps.items() if k != local}
                self.env[local] = (v.moved + size, rest)
                return v
            self.env[local] = (v.moved + (v.literal if v.node is None or self.size(t) <= 4 else 0), v.steps)
        if v.node is not None and self.size(t) >= 4:
            self.out["store"].append((address.node, v.node))
        return v

    def call(self, e: dict, inner: list) -> Value:
        callee, args = bare(inner[0]), inner[1:]
        target = self.place(callee) if callee.get("kind") == "DeclRefExpr" else None
        name = target[1] if target and target[0] == "F" else None
        values = [self.value(x) for x in args]
        for v, x in zip(values, args):
            self.taken(v, x)
        if name == "port_ptr_to_slot" or name == "port_slot_to_ptr":
            n = self.new()
            source = values[0].node if values else None
            self.out["slots"].append((self.new() if source is None else source, n,
                                      1 if name == "port_ptr_to_slot" else -1, self.line, self.function))
            return Value(n)
        if name in BIG_ENDIAN:
            width, rw = BIG_ENDIAN[name]
            if values and values[0].node is not None:
                self.out["big"].append([values[0].node, self.line, self.name(args[0]), width, rw,
                                        values[0].steps, values[0].strides])
            return Value()
        if name == "port_dl_addr":
            return values[0] if values else Value()
        if name == HEAP or name == "port_heap_alloc":
            size = self.constant(args[0]) if args else None
            if size is None and values and values[0].node is None and not values[0].steps:
                size = values[0].literal + values[0].moved
            place = ("H", self.rel, self.heap)
            self.heap += 1
            self.out["sizes"][place] = (size, self.line)
            return Value(self.at(place))
        for table, blocks in ((COPIES, True), (CLEARS, False)):
            if name in table and len(values) > max(table[name]):
                order = table[name]
                size = self.constant(args[order[-1]])
                to = values[order[0]]
                if size is not None:
                    self.row(to.node, size, "size")
                    self.site(to, self.name(args[order[0]]), size, "b", "b")
                if blocks:
                    source = values[order[1]]
                    if size is not None:
                        self.row(source.node, size, "size")
                        self.site(source, self.name(args[order[1]]), size, "b", "b")
                    if to.node is not None and source.node is not None and (size or 0) <= LARGEST_COPY:
                        self.out["blocks"].append((to.node, source.node, size or 0))
                    if to.node is not None and source.node is not None:
                        self.out["moves"].append((to.node, source.node, size or 0, self.line))
                return Value(to.node)
        self.recent = {}
        ret = self.new()
        nodes = [v.node for v in values]
        if name:
            self.out["calls"].append((name, nodes, ret))
        else:
            f = self.value(inner[0])
            if f.node is not None:
                self.out["pointers"].append((f.node, nodes, ret))
        return Value(ret)

    # -- Statements. The environment (self.env) says how far each local variable has moved here.
    def merge(self, a: dict, b: dict) -> dict:
        return {k: (min(a[k][0], b[k][0]), a[k][1]) for k in a if k in b and a[k][1] == b[k][1]}

    def statement(self, s: dict) -> Value | None:
        k = s.get("kind")
        inner = children(s)
        self.where(s)
        if k in ("IfStmt", "ForStmt", "WhileStmt", "DoStmt", "SwitchStmt", "LabelStmt", "CaseStmt", "DefaultStmt"):
            self.recent = {}
        if k == "DeclStmt":
            for d in inner:
                if d.get("kind") == "VarDecl":
                    self.variable(d)
                else:
                    self.declare(d)
            return None
        if k == "ReturnStmt":
            if inner:
                v = self.value(inner[0])
                self.taken(v, inner[0])
                self.flow(v.node, self.result)
            return None
        if k == "IfStmt":
            self.value(inner[0])
            before = dict(self.env)
            self.statement(inner[1])
            then = self.env
            self.env = before
            if len(inner) > 2:
                self.env = dict(before)
                self.statement(inner[2])
            self.env = self.merge(then, self.env)
            self.recent = {}
            return None
        if k in ("ForStmt", "WhileStmt", "DoStmt"):
            self.loop(s, k)
            self.recent = {}
            return None
        if k == "SwitchStmt":
            for x in inner[:-1]:
                self.value(x)
            before = dict(self.env)
            self.statement(inner[-1])
            self.env = self.merge(before, self.env)
            return None
        if k in ("CompoundStmt", "LabelStmt", "CaseStmt", "DefaultStmt", "AttributedStmt"):
            for x in inner:
                if k != "CaseStmt" or x.get("kind") != "ConstantExpr":
                    self.statement(x)
            return None
        if k in ("NullStmt", "BreakStmt", "ContinueStmt", "GotoStmt", "IndirectGotoStmt", "GCCAsmStmt"):
            return None
        if k and k.endswith("Decl"):
            self.declare(s)
            return None
        return self.value(s)

    def loop(self, s: dict, kind: str) -> None:
        parts = [c if isinstance(c, dict) else {} for c in s.get("inner") or ()]
        if kind == "ForStmt":
            init, _, cond, step, body = (parts + [{}] * 5)[:5]
        elif kind == "WhileStmt":
            init, cond, step, body = {}, parts[0], {}, parts[-1]
        else:
            init, cond, step, body = {}, parts[-1], {}, parts[0]
        if init.get("kind"):
            self.statement(init)
        before = dict(self.env)
        first_site, first_use = len(self.out["sites"]), len(self.pending)
        first_stride = len(self.out["strides"])
        test = self.test(cond) if kind != "DoStmt" else None
        self.line_of(cond)
        if cond.get("kind") and kind != "DoStmt":
            self.value(cond)
        if body.get("kind"):
            self.statement(body)
        if step.get("kind"):
            self.line_of(step)
            self.value(step)
        if kind == "DoStmt":
            test = self.test(cond)
            if cond.get("kind"):
                self.line_of(cond)
                self.value(cond)
        after = self.env
        delta = {v: after[v][0] - before[v][0] for v in before
                 if v in after and after[v][1] == before[v][1] and after[v][0] != before[v][0]}
        most = None if test is None else self.trips(test, delta, kind)
        trips = None if leaves(body) else most
        for stride in self.out["strides"][first_stride:]:
            v = stride[3]
            if v in delta:                    # the counter moves by more than 1: so much longer is the step
                if most and test[0] == v and delta[v] > 0 and before[v][0] >= 0 and not stride[2]:
                    stride[2] = stride[1] * (before[v][0] + most * delta[v])
                stride[1], stride[3] = stride[1] * abs(delta[v]), None
        for node, v, per, line, how in self.pending[first_use:]:
            if v in delta and abs(per) < 4 and abs(per * delta[v]) >= 4:
                self.out["rows"].append((node, line, how, abs(per * delta[v])))
        if trips is not None and trips > 1:
            for site in self.out["sites"][first_site:]:
                more = (trips - 1) * sum(per * delta.get(v, 0) for v, per in site[11].items())
                if more > 0:
                    site[9] += more
        self.env = {}
        for v, (moved, steps) in before.items():
            if v not in after:
                continue
            if v in delta:
                if trips is not None:
                    self.env[v] = (moved + trips * delta[v], steps)
                elif kind == "DoStmt":
                    self.env[v] = after[v]
                else:
                    self.env[v] = (moved, steps)
            elif after[v] == before[v]:
                self.env[v] = before[v]

    def line_of(self, e: dict) -> None:
        if e.get("kind"):
            self.where(e)

    def test(self, cond: dict) -> tuple | None:
        """(variable, its value when the condition is tested, operator, limit) of `i < 10`."""
        c = bare(cond) if cond.get("kind") else {}
        inner = children(c)
        if c.get("kind") != "BinaryOperator" or len(inner) != 2 or c.get("opcode") not in ("<", "<=", "!=", ">", ">="):
            return None
        limit, v = self.constant(inner[1]), self.is_local(inner[0])
        if limit is None or v is None or v not in self.env or self.env[v][1]:
            return None
        return v, self.env[v][0], c["opcode"], limit

    @staticmethod
    def trips(test: tuple, delta: dict, kind: str) -> int | None:
        v, start, op, limit = test
        d = delta.get(v)
        if not d:
            return None
        if op in (">", ">="):
            start, limit, d, op = -start, -limit, -d, {">": "<", ">=": "<="}[op]
        if op == "!=" and (limit - start) % d:
            return None
        if op != "!=" and d < 0:
            return None
        n = (limit - start) // d if op == "!=" else -((start - limit - (op == "<=")) // d)
        n = max(0, n) + (kind == "DoStmt")
        return n if n < 100000 else None

    def local(self, name: str | None) -> tuple:
        """A new local variable, named so that both views of the file agree on it."""
        self.names[(self.function, name)] += 1
        return ("V", self.rel, self.function, name, self.names[(self.function, name)])

    def variable(self, d: dict) -> None:
        self.where(d)
        t = self.type(d)
        if d.get("storageClass") == "extern":
            self.extern(d)
            return
        place = self.locals[d["id"]] = self.local(d.get("name"))
        if self.types.size(t):
            self.out["sizes"][place] = (self.types.size(t), self.line)
        if t[0] in ("i", "d", "p"):
            self.out["scalars"].append((place, 0, 4 if t[0] == "p" else self.size(t), d.get("name"), self.line))
        inner = children(d)
        if not d.get("init") or not inner:
            self.env.pop(d["id"], None)
            return
        x = inner[-1]
        if x.get("kind") == "InitListExpr":
            self.initial(place, 0, t, x)
            return
        v = self.value(x)
        self.taken(v, x)
        if t[0] == "r":
            if v.node is not None:
                self.out["blocks"].append((self.at(place), v.node, self.flat.size(t) or 0))
                self.out["moves"].append((self.at(place), v.node, self.flat.size(t) or 0, self.line))
            return
        self.env[d["id"]] = (v.moved + (v.literal if v.node is None or self.size(t) <= 4 else 0), v.steps)
        if v.node is not None and self.size(t) >= 4:
            self.out["store"].append((self.at(place), v.node))

    def initial(self, place: tuple, base: int, t: tuple, x: dict) -> None:
        for i, c in enumerate(children(x)):
            if t[0] == "a":
                ct, offset = t[2], i * (self.flat.size(t[2]) or 0)
            elif t[0] == "r":
                laid = self.flat.layout(t[1])
                fields = [f for f in self.types.records[t[1]][2]] if laid else []
                if i >= len(fields):
                    return
                offset, ct, _ = laid[2].get(fields[i][0], (0, ("?",), 0))
            else:
                return
            if c.get("kind") == "InitListExpr":
                self.initial(place, base + offset, ct, c)
            else:
                v = self.value(c)
                if ct[0] in ("i", "d", "p") and self.constant(c) != 0:
                    self.out["scalars"].append((place, base + offset, 4 if ct[0] == "p" else self.size(ct), place[3],
                                                self.line))
                if v.node is not None and self.size(ct) >= 4:
                    self.out["store"].append((self.at(place, base + offset), v.node))

    def extern(self, d: dict) -> None:
        t = self.type(d)
        leaf = t
        while leaf[0] == "a":
            leaf = leaf[2]
        header = "includedFrom" in ((d.get("loc") or {}).get("expansionLoc") or d.get("loc") or {})
        record = self.types.records.get(leaf[1]) if leaf[0] == "r" else None
        addresses = any(x[3] for x in self.types.leaves(leaf, limit=64)) if leaf[0] in ("r", "p") else False
        self.out["externs"][d.get("name")] = (self.types.size(t), (d.get("type") or {}).get("qualType", ""), header,
                                              self.types.size(leaf), leaf[0], addresses,
                                              (record[1] if record else None))

    # -- The file.
    def run(self, tree: dict) -> dict:
        top = children(tree)
        for node in top:
            if node.get("kind") in ("TypedefDecl", "RecordDecl"):
                self.declare(node)
        for node in top:
            if node.get("kind") == "FunctionDecl" and node.get("storageClass") == "static":
                self.statics.add(node.get("name"))
            elif node.get("kind") == "VarDecl":
                if node.get("storageClass") == "extern" or not node.get("init"):
                    self.extern(node)
        for node in top:
            if node.get("kind") != "FunctionDecl":
                continue
            body = [c for c in children(node) if c.get("kind") == "CompoundStmt"]
            if not body or "includedFrom" in (node.get("loc") or {}):
                continue                      # (port.h's small functions, READ_BE32's for example, pass no address on)
            self.function = node.get("name")
            if self.function in (HEAP, FREE):
                continue
            self.result = self.new()
            self.env, self.pending, self.recent = {}, [], {}
            parameters = []
            for p in children(node):
                if p.get("kind") == "ParmVarDecl":
                    self.where(p)
                    place = self.locals[p["id"]] = self.local(p.get("name"))
                    self.env[p["id"]] = (0, {})
                    t = self.type(p)
                    if t[0] in ("i", "d", "p"):
                        self.out["scalars"].append((place, 0, 4 if t[0] == "p" else self.size(t), p.get("name"),
                                                    self.line))
                    parameters.append(place)
            self.out["functions"][self.function] = (parameters, self.result, self.function in self.statics)
            self.statement(body[0])
        self.out["nodes"] = self.count
        self.out["bit-fields"] = sorted({self.types.called.get(rid) or "a struct without a name" for rid, (_, _, fields)
                                         in self.types.records.items() if any(f[3] is not None for f in fields)})
        for site in self.out["sites"]:
            site[12] = self.stepped_through(site[11], site[12])
            site[11] = bool(site[11])
        for site in self.out["big"]:
            site[5:] = [self.stepped_through(site[5], site[6])]
        self.out["strides"] = [tuple(s[:3]) for s in self.out["strides"]]
        return self.out


    def stepped_through(self, steps: dict, strides: tuple) -> tuple:
        """The entries of out["strides"] for a use of memory: its own, and those of the pointers it goes through."""
        found = set(strides)
        for v in steps:
            found |= self.walked.get(v, set())
        return tuple(sorted(found))


def leaves(body: dict) -> bool:
    """Whether a loop's body can leave the loop or skip a part of itself."""
    stack = [body]
    while stack:
        n = stack.pop()
        if n.get("kind") in ("BreakStmt", "GotoStmt", "ReturnStmt", "ContinueStmt"):
            return True
        stack.extend(children(n))
    return False
# ---------------------------------------------------------------------------------------------------------------------
# The whole program: joins the files' constraints and works out which objects each address can name.
# ---------------------------------------------------------------------------------------------------------------------
MOST_OFFSETS = 48        # offsets kept for one object at one node; more means an address that a loop walks
_SYMBOL = re.compile(r"D_(8[0-9A-F]{7})$")
_ROM_NAME = re.compile(r"D_(?:[0-7][0-9A-F]{7}|[0-9A-F]{1,7})$")


class Memory:
    """The program's variables on the N64: which record of RECORDS a name or an address belongs to."""

    def __init__(self, decomp, used: set):
        # RECORDS gives the addresses of the set "match": the main program's memory, and that of its overlays (overlay
        # 4). In a memory configuration without those overlays, other overlays have their code and data at the same
        # addresses (overlay 3's data, with its jump tables, lies where overlay 4's BSS has arrays of "node"), so an
        # address of RECORDS outside the main program counts there only when the configuration has the match set's
        # overlays. (Taken as records, overlay 3's data made "node" an object at every offset, and the solver grew
        # past 8 GB on the set "boot".)
        main = next(s for s in decomp.build["segments"] if s["name"] == "main")
        theirs = set(decomp.choices["SET_OVERLAYS"]["match"]) & set(decomp.overlays)

        def known(a: int) -> bool:
            return main["vram"] <= a < main["bss_vram"] + main["bss_size"] or bool(theirs)

        self.arrays = []                  # (first address, end, record, row size)
        for name, r in RECORDS.items():
            for symbol, count in r["arrays"].items():
                a = int(symbol[2:], 16)
                if known(a):
                    self.arrays.append((a, a + count * r["size"], name, r["size"]))
            for symbol in r.get("names", ()):
                a = int(symbol[2:], 16)
                if known(a):
                    self.arrays.append((a, a + r["size"], name, r["size"]))
            for overlay, arrays in r.get("overlay arrays", {}).items():
                if overlay not in decomp.overlays:
                    continue              # another overlay's data lies at these addresses in this configuration
                for symbol, count in arrays.items():
                    a = address_of(symbol)
                    self.arrays.append((a, a + count * r["size"], name, r["size"]))
        self.others = {int(s[2:], 16) for r in RECORDS.values() for s in r.get("names", ())}
        self.words, self.zeros, self.labels = rom_words(decomp)     # address -> the address that the ROM puts there
        for name, r in RECORDS.items():   # records that only lists of addresses in the ROM's data name
            for symbol in r.get("listed by", ()):
                a = int(symbol[2:], 16)
                while known(a) and self.words.get(a):
                    b = self.words[a]
                    while self.words.get(b):
                        self.arrays.append((self.words[b], self.words[b] + r["size"], name, r["size"]))
                        b += 4
                    a += 4
        self.arrays = sorted(set(self.arrays))
        self.starts = [a[0] for a in self.arrays]
        self.symbols = sorted(int(m.group(1), 16) for m in map(_SYMBOL.match, used) if m)
        self.first = min(self.words, default=0)
        self.labels = sorted(self.labels | set(self.symbols))     # also those that no C file uses
        self.extent: dict = {}            # symbol address -> its declared size, filled in by the checker
        self.known: dict = {}

    def record_at(self, address: int) -> tuple | None:
        """(record, offset in it, whether an array starts here)"""
        i = bisect.bisect_right(self.starts, address) - 1
        if i >= 0 and address < self.arrays[i][1]:
            start, _, name, size = self.arrays[i]
            return name, (address - start) % size, address == start and start not in self.others
        return None

    def name(self, symbol: str, pc: bool) -> tuple:
        """(object, offset) of a global variable."""
        key = (symbol, pc)
        if key not in self.known:
            m = _ARRAY_NAME.match(symbol)     # (also a collision name: D_80150640_ovl2 is an array of RECORDS)
            place = (("g", symbol), 0)
            hit = self.record_at(int(m.group(1), 16)) if m else None
            if hit:
                name, offset, first = hit
                if not pc or RECORDS[name]["rule"] == N64_LAYOUT or first:
                    place = (("R", name), offset)
                else:                     # a name for a place inside records whose layout the PC changes
                    place = (("I", name, offset, symbol), 0)
            self.known[key] = place
        return self.known[key]

    def at(self, address: int, place: bool = False) -> tuple | None:
        """(object, offset) of an address in the ROM's data: the one that a word points to, or (place) the one that a
        word lies in. A word can point to a label that no C file names; it is then an object of its own."""
        hit = self.record_at(address)
        if hit:
            return ("R", hit[0]), hit[1]
        i = bisect.bisect_right(self.symbols, address) - 1
        start = self.symbols[i] if i >= 0 else 0
        if address < self.first and address != start:
            return None                   # in the code, where no function starts: a number
        if not place and address - start >= self.extent.get(start, 1 << 32 if address == start else 1):
            start = self.labels[max(bisect.bisect_right(self.labels, address) - 1, 0)]
            if address - start >= self.extent.get(start, 1 << 32):
                return ("g", f"the data at 0x{address:08X}"), 0         # behind a variable, with no name of its own
        return None if not 0 <= address - start <= 0x8000 else (("g", f"D_{start:08X}"), address - start)


def rom_words(decomp) -> tuple:
    """The data that the ROM fills: ({address: word} for the words that are addresses, the addresses of the words that
    are 0, the addresses of its labels)."""
    words, zeros, labels = {}, set(), set()
    line = re.compile(r"\s*/\*\s*[0-9A-F]+\s+([0-9A-F]{8})\s+([0-9A-F]{8})\s*\*/")
    for name, area, files in decomp._data_blocks():
        for file in files:
            if not (decomp.root / file).is_file():
                raise Failure(f"{file}: not found. This tool follows the addresses in the ROM's data, which build.py's "
                              "first run extracts from your ROM")
        if name == port_calls.MAIN:
            labels.update(decomp._main_data(files)[0].values())
            found = [(int(m.group(1), 16), int(m.group(2), 16)) for file in files for m in
                     map(line.match, (decomp.root / file).read_text(encoding="utf-8").splitlines()) if m]
        else:
            starts, _, found = decomp._overlay_data(name, area, files[0])
            labels.update(starts.values())
        words.update({a: w for a, w in found if 0x80000400 <= w < 0x80200000})
        zeros.update(a for a, w in found if w == 0)
    return words, zeros, labels


class Program:
    """One view (N64 or PC) of all the files, solved."""

    def __init__(self, files: list, memory: Memory, decomp, pc: bool):
        self.pc = pc
        self.files = files
        total, self.base = 0, {}
        for f in files:
            self.base[f["file"]] = total
            total += f["nodes"]
        self.points = [set() for _ in range(total)]
        self.copy = [[] for _ in range(total)]
        self.adds = [[] for _ in range(total)]
        self.loads = [[] for _ in range(total)]
        self.stores = [[] for _ in range(total)]
        self.slots = [[] for _ in range(total)]
        self.calls = [[] for _ in range(total)]
        self.blocks = [[] for _ in range(total)]
        self.cells: dict = {}
        self.by_object = defaultdict(dict)
        self.spans = defaultdict(set)
        self.full = set()                 # (node, object) whose offsets were cut off at MOST_OFFSETS
        self.held: dict = {}              # node -> object -> how many of its offsets the node holds
        # each place (object, offset) once, shared by all the nodes that hold it: on the set "boot" the nodes hold
        # tens of millions of places, and a tuple of its own for each would take most of the memory
        self.places: dict = {}
        self.functions: dict = {}
        self.unknown = Counter()
        self.memory, self.decomp = memory, decomp
        self._join()
        self._solve()

    def _node(self) -> int:
        self.points.append(set())
        for table in (self.copy, self.adds, self.loads, self.stores, self.slots, self.calls, self.blocks):
            table.append([])
        self.delta.append(set())
        self.edges.append(set())
        return len(self.points) - 1

    def cell(self, place: tuple) -> int:
        n = self.cells.get(place)
        if n is None:
            n = self.cells[place] = self._node()
            obj, offset = place
            self.by_object[obj][offset] = n
            for to, moved, low, high in list(self.spans[obj]):
                if low <= offset < high:
                    self.edge(n, self.cell((to, offset + moved)))
        return n

    def place(self, p: tuple) -> tuple | None:
        """(object, offset) of a variable; None for a name of a place in the ROM, which is no memory."""
        if p[0] == "g":
            return None if _ROM_NAME.match(p[1]) else self.memory.name(p[1], self.pc)
        return p, 0

    def _join(self) -> None:
        self.delta = [set() for _ in self.points]
        self.edges = [set() for _ in self.points]
        for f in self.files:
            b = self.base[f["file"]]
            for a, c in f["copy"]:
                self.copy[a + b].append(c + b)
            for a, c, amount in f["add"]:
                self.adds[a + b].append((c + b, amount))
            for a, c in f["load"]:
                self.loads[a + b].append(c + b)
            for a, c in f["store"]:
                self.stores[a + b].append(c + b)
            for a, c, way, _, _ in f["slots"]:
                self.slots[a + b].append((c + b, way))
            for to, source, size in f["blocks"]:
                self.blocks[to + b].append((True, source + b, size))
                self.blocks[source + b].append((False, to + b, size))
            for name, (parameters, result, static) in f["functions"].items():
                self.functions[(name, f["file"]) if static else (name, "")] = (parameters, result + b)
        for f in self.files:
            b = self.base[f["file"]]
            for node, p, offset in f["start"]:
                at = self.place(p)
                if at:
                    self.points[node + b].add((at[0], at[1] + offset))
            for name, args, ret in f["calls"]:
                self._call(self.find(name, f["file"]), [None if a is None else a + b for a in args], ret + b, name)
            for node, args, ret in f["pointers"]:
                self.calls[node + b].append(([None if a is None else a + b for a in args], ret + b))
        # the ROM's data: addresses in tables, and in records
        externs = {}
        for f in self.files:
            for name, e in f["externs"].items():
                externs.setdefault(name, e)
        # the words are read as the first overlay sees memory: in one memory configuration (run()) it sees the others
        area = f"overlay {self.decomp.overlays[0]}" if self.decomp.overlays else port_calls.MAIN
        targets, unnamed = {}, {}         # what each word points to; data that only such words name: start -> object
        code = [self.decomp.code[ov] for ov in self.decomp.overlays]
        for address, word in self.memory.words.items():
            function = self.decomp.functions_at(word, area)
            if not function and any(low <= word < high for low, high in code):
                # a place inside an overlay's code where no function starts: a word of a switch's jump table (jtbl_
                # in the overlay's data), not an address of data. (Memory.at leaves out the main program's code, which
                # lies below all data.) Taken as data, the jump tables of overlay 3 made hundreds of objects that
                # every table read reached, and the solver grew past 8 GB on the set "boot".
                continue
            there = targets[address] = (("F", function[0], ""), 0) if function else self.memory.at(word)
            if there and there[0][0] == "g":
                unnamed[word - there[1]] = there[0]
        starts = sorted(unnamed)
        for address, there in targets.items():
            here = self.memory.at(address, True)
            if there is None or here is None or here[1] > 0x4000:
                continue
            obj, offset = here
            e = externs.get(obj[1]) if obj[0] == "g" else None
            # a table of addresses: any of them can be read through a variable index (a table without a size ends at the
            # first word that is no address, after a first one that can be 0; but one of functions can have gaps)
            if e and e[4] == "p" and (there[0][0] == "F" or (
                    offset < e[0] // e[3] * 4 if e[0] else
                    all(address - back in self.memory.words or back == offset and address - back in self.memory.zeros
                        for back in range(0, offset + 4, 4)))):
                self.points[self.cell((obj, 0))].add(there)
            self.points[self.cell((obj, offset))].add(there)
            i = bisect.bisect_right(starts, address) - 1
            if i >= 0 and address - starts[i] < 0x1000 and unnamed[starts[i]] != obj:
                self.points[self.cell((unnamed[starts[i]], address - starts[i]))].add(there)

    def find(self, name: str, file: str) -> tuple | None:
        """The definition that a name means in a file (an overlay's function by its address name, as at the link)."""
        hit = self.functions.get((name, file)) or self.functions.get((name, ""))
        if hit is None:
            for other in self.decomp.functions_named(name, self.decomp.area_of_file(file)):
                hit = self.functions.get((other, ""))
                if hit:
                    break
        return hit

    def _call(self, target: tuple | None, args: list, ret: int, name: str = "") -> None:
        if target is None:
            self.unknown[name] += 1
            return
        for a, p in zip(args, target[0]):
            if a is not None:
                self.edge(a, self.cell((p, 0)), False)
        self.edge(target[1], ret, False)

    # -- Solving: addresses move along the constraints until nothing changes.
    def edge(self, a: int, b: int, now: bool = True) -> None:
        if b not in self.edges[a]:
            self.edges[a].add(b)
            self.copy[a].append(b)
            if now:
                self.put(b, self.points[a])

    def put(self, n: int, places) -> None:
        have, fresh = self.points[n], self.delta[n]
        grown = False
        for p in places:
            if p[0][0] == "R":                # every row of a record's arrays is the same object
                p = p[0], p[1] % RECORDS[p[0][1]]["size"]
            if p in have or not -0x5000 <= p[1] < 0x20000:    # (D_801667C0 lies 0x4650 bytes before its records)
                continue
            held = self.held.setdefault(n, {})
            if held.get(p[0], 0) >= MOST_OFFSETS:
                self.full.add((n, p[0]))
                continue
            held[p[0]] = held.get(p[0], 0) + 1
            p = self.places.setdefault(p, p)
            have.add(p)
            fresh.add(p)
            grown = True
        if grown and n not in self.waiting:
            self.waiting.add(n)
            self.queue.append(n)

    def span(self, to: tuple, source: tuple, size: int) -> None:
        """A block copy: every cell in the source goes to the same place in the copy."""
        if to[0][0] in "FS" or source[0][0] in "FS" or to == source:
            return
        key = (to[0], to[1] - source[1], source[1], source[1] + size)
        spans = self.spans[source[0]]
        if key in spans or len(spans) > 300:
            return
        spans.add(key)
        for offset, n in list(self.by_object[source[0]].items()):
            if key[2] <= offset < key[3]:
                self.edge(n, self.cell((to[0], offset + key[1])))

    def _solve(self) -> None:
        self.waiting, self.queue = set(), deque()
        for n, p in enumerate(self.points):
            if p:
                self.delta[n] = set(p)
                self.waiting.add(n)
                self.queue.append(n)
        self.waiting.update(())
        for f in self.files:                  # PTR_TO_SLOT of an address this tool does not know is a handle too
            for a, c, way, _, _ in f["slots"]:
                if way == 1:
                    self.put(c + self.base[f["file"]], [(("S", ("?",)), 0)])
        while self.queue:
            n = self.queue.popleft()
            self.waiting.discard(n)
            new, self.delta[n] = self.delta[n], set()
            for b in self.copy[n]:
                self.put(b, new)
            for b, amount in self.adds[n]:
                self.put(b, [(o, at + amount) for o, at in new if o[0] != "F"])
            for b, way in self.slots[n]:
                if way == 1:
                    self.put(b, [(("S", o), at) for o, at in new if o[0] not in "S"])
                else:
                    self.put(b, [(o[1], at) for o, at in new if o[0] == "S" and o[1] != ("?",)])
            if self.loads[n] or self.stores[n]:
                for p in new:
                    if p[0][0] in "FS":
                        continue
                    c = self.cell(p)
                    for b in self.loads[n]:
                        self.edge(c, b)
                    for b in self.stores[n]:
                        self.edge(b, c)
            for target, other, size in self.blocks[n]:
                for p in new:
                    for q in list(self.points[other]):
                        self.span(p, q, size) if target else self.span(q, p, size)
            for args, ret in self.calls[n]:
                for p in new:
                    if p[0][0] == "F":
                        hit = self.functions.get((p[0][1], p[0][2])) or self.find(p[0][1], p[0][2] or "src/main/x.c")
                        if hit:
                            for a, q in zip(args, hit[0]):
                                if a is not None:
                                    self.edge(a, self.cell((q, 0)))
                            self.edge(hit[1], ret)

    def show_node(self, n: int) -> str:
        """Where a node of the solver comes from, for the summary."""
        for f in self.files:
            if self.base[f["file"]] <= n < self.base[f["file"]] + f["nodes"]:
                return Path(f["file"]).stem
        obj = next((p[0] for p, c in self.cells.items() if c == n), ("?", "?", "?", "?"))
        return obj[2] if obj[0] == "V" else str(obj[1])

    def holds(self, place: tuple) -> set:
        n = self.cells.get(place)
        return self.points[n] if n is not None else set()
# ---------------------------------------------------------------------------------------------------------------------
# Reading the files
# ---------------------------------------------------------------------------------------------------------------------
# The port's flags, without those that only decide what is an error: a file that does not compile yet is read too.
READ_FLAGS = [f for f in port_calls.PC_FLAGS if not f.startswith("-Werror") and f != "-g"] + [
    "-w", "-Wno-int-conversion", "-Wno-incompatible-function-pointer-types", "-Wno-implicit-function-declaration"]


def syntax_tree(clang: str, root: str, rel: str, pc: bool, text: str | None = None) -> tuple:
    flags = [port_calls.CLANG_TARGET, *READ_FLAGS] if pc else [port_calls.N64_TARGET, *port_calls.N64_FLAGS]
    proc = subprocess.run([clang, *flags, *port_calls.DUMP_FLAGS, *(["-x", "c", "-"] if text else [rel])], cwd=root,
                          capture_output=True, input=text.encode() if text else None)
    errors = proc.stderr.decode("utf-8", "replace")
    try:
        return json.loads(proc.stdout), errors
    except ValueError:
        return None, errors[-800:] or "clang gave no syntax tree"


def read_file(job: tuple) -> list:
    """One file in its two views (each worker process runs this)."""
    clang, root, rel = job
    sys.setrecursionlimit(20000)
    source, out, fields = (Path(root) / rel).read_bytes(), [], {}
    for pc in (False, True):
        tree, errors = syntax_tree(clang, root, rel, pc)
        if tree is None:
            out.append({"file": rel, "pc": pc, "failed": errors})
            continue
        reader = Reader(rel, source, 8 if pc else 4, fields)
        read = reader.run(tree)
        if not pc:
            fields = reader.types.field_offsets()
        read["errors"] = sum(1 for line in errors.splitlines() if " error: " in line)
        read["pc"] = pc
        out.append(read)
    return out


class PcType:
    """A record's PC type, paired with the layout it has when an address takes 4 bytes."""

    def __init__(self, record: str, name: str, pc: Types, n64: Types):
        self.name, self.problem = name, ""
        ids = [t.names.get(name) or t.names.get("struct " + name) for t in (pc, n64)]
        t8, t4 = ("r", ids[0]), ("r", ids[1])
        self.size, small = pc.size(t8), n64.size(t4)
        small = (small or 0) + RECORDS[record].get("tail", 0)
        if small != RECORDS[record]["size"]:
            self.problem = (f"{name} with 4-byte addresses has 0x{small:X} bytes, not the record's "
                            f"0x{RECORDS[record]['size']:X}, so its offsets cannot be paired")
        self.fields = [(a[0], a[1], b[0], b[1], a[2], a[3]) for a, b in zip(n64.leaves(t4), pc.leaves(t8))]
        self.starts = [f[0] for f in self.fields]

    def field(self, offset: int) -> tuple | None:
        """(N64 offset, N64 size, PC offset, PC size, name, is an address) of the field that holds an N64 offset."""
        i = bisect.bisect_right(self.starts, offset) - 1
        while i > 0 and self.starts[i - 1] == self.starts[i]:
            i -= 1
        if i >= 0 and offset < self.fields[i][0] + max(self.fields[i][1], 1):
            return self.fields[i]
        return None

    def place(self, offset: int) -> int | None:
        """Where an N64 offset lies on the PC, also one in the padding between two fields (None: not to tell)."""
        f = self.field(offset)
        if f:
            return f[2] + offset - f[0] if offset == f[0] or not f[5] else None
        return None


def header_types(clang: str, root: Path, records: dict) -> dict:
    """{record: PcType} for the records whose PC type include/port.h or include/port_decls.h has."""
    tree, errors = syntax_tree(clang, str(root), "", True, '#include "common.h"\n')
    if tree is None:
        raise Failure(f"clang gave no syntax tree for include/common.h on the PC:\n{errors}")
    views = []
    for word in (8, 4):
        t = Types(word)
        for node in children(tree):
            if node.get("kind") in ("TypedefDecl", "RecordDecl"):
                t.declare(node)
        views.append(t)
    found = {}
    for record, r in records.items():
        name = r.get("type")
        if r["rule"] == PC_LAYOUT and name and (name in views[0].names or "struct " + name in views[0].names):
            found[record] = PcType(record, name, *views)
    return found


# ---------------------------------------------------------------------------------------------------------------------
# The rules
# ---------------------------------------------------------------------------------------------------------------------
CLASSES = {
    "a": "files disagree, or differ from the record's PC type",
    "b": "an address in fewer than 8 bytes",
    "c": "outside the object",
    "d": "differs from the N64 layout that the record keeps",
    "e": "handle stored or used without PTR_TO_SLOT or SLOT_TO_PTR",
    "f": "the same bytes in two widths, or a bit-field",
    "w": "a long: 4 bytes on 64-bit Windows, 8 on Linux (--llp64)",
}


def short(file: str) -> str:
    return Path(file).stem


def hexa(n: int) -> str:
    return f"-0x{-n:X}" if n < 0 else f"+0x{n:X}"


class Checker:
    def __init__(self, facts: list, decomp, types: dict):
        self.types = types
        used = set().union(*(f["uses"] for f in facts))
        self.memory = Memory(decomp, used)
        self.n64_files = {f["file"]: f for f in facts if not f["pc"]}
        self.pc_files = {f["file"]: f for f in facts if f["pc"]}
        for f in self.n64_files.values():
            for name, e in f["externs"].items():
                m = _SYMBOL.match(name)
                if m and e[0]:
                    a = int(m.group(1), 16)
                    self.memory.extent[a] = max(self.memory.extent.get(a, 0), e[0])
        self.n64 = Program(list(self.n64_files.values()), self.memory, decomp, False)
        self.pc = Program(list(self.pc_files.values()), self.memory, decomp, True)
        self.heaps = {}                   # a heap block -> the record it holds, by the pointer to it
        for name, r in RECORDS.items():
            if r.get("heap"):
                for view in (self.n64, self.pc):
                    for obj, _ in view.holds((("g", r["heap"]), 0)):
                        if obj[0] == "H":
                            self.heaps[obj] = name
        self.found: dict = {}             # (class, file, what, detail) -> [record, lines]
        self.counts = defaultdict(Counter)
        self.missing = defaultdict(set)   # address fields that RECORDS does not name
        self.no_object = defaultdict(int)
        self.no_partner = defaultdict(int)
        self.only_pc = 0                  # uses that only the PC's text has
        self.compare = defaultdict(lambda: defaultdict(set))
        self.compare_rows = defaultdict(lambda: defaultdict(set))
        self.names_inside = defaultdict(set)
        self.outside = defaultdict(set)   # object -> uses outside it on the PC: (file, line, start, end)
        self.wide = defaultdict(lambda: defaultdict(set))       # object -> PC offset -> its 8-byte address uses
        self.inside = defaultdict(lambda: defaultdict(set))     # the same for all other uses
        self.port_data: list = []         # (variable, declared size, size that its users need, those files)
        self.sites = defaultdict(list)    # findings from comparing files, one place in the code at a time
        self.together = defaultdict(set)
        self._sizes()
        # what the handle fields get on the PC: a whole address among it is reported where it is stored, not where the
        # field is read
        self.in_handles = {p for name, r in RECORDS.items() if r["rule"] == N64_LAYOUT for field in r["fields"]
                           for p in self.pc.holds((("R", name), field))}
        self.pc_symbols = sorted(int(m.group(1), 16) for m in
                                 map(_SYMBOL.match, set().union(*(f["uses"] for f in self.pc_files.values()))) if m)
        self.widths = Widths(self)
        for file in self.n64_files:
            self._file(file)
        self.widths.judge()
        self._disagreements()
        self._outside()

    # -- Findings.
    def report(self, cls: str, file: str, line: int, record: str, what: str, detail: str) -> None:
        self.found.setdefault((cls, file, what, detail), [record, set()])[1].add(line)

    @staticmethod
    def some(files: list, n: int = 3) -> str:
        names = [short(f) for f in files]
        return ", ".join(names[:n]) + (f" and {len(names) - n} more" if len(names) > n else "")

    def those(self, files) -> str:
        return f"{plural(len(files), 'file')} ({self.some(sorted(files))})"

    # -- Objects.
    def record(self, obj: tuple) -> str | None:
        return obj[1] if obj[0] in "RI" else self.heaps.get(obj)

    @staticmethod
    def show(obj: tuple) -> str:
        if obj[0] == "g":
            return obj[1]
        if obj[0] == "H":
            return f"heap block {obj[2] + 1} of {short(obj[1])}"
        if obj[0] == "V":
            return f"{obj[3]} in {obj[2]}"
        return obj[3] if obj[0] == "I" else obj[1]

    def _sizes(self) -> None:
        """The size of each object on the PC. A variable's is that of its largest declaration; one that some file
        declares without a size has none, unless include/port_decls.h gives it one."""
        self.size, self.made, header, loose = {}, {}, {}, set()
        for f in self.pc_files.values():
            self.size.update({obj: s for obj, (s, _) in f["sizes"].items()})
            self.made.update({obj: line for obj, (_, line) in f["sizes"].items()})
            for name, e in f["externs"].items():
                obj = ("g", name)
                if e[2] and e[0]:
                    header[obj] = e[0]
                elif e[0]:
                    self.size[obj] = max(self.size.get(obj) or 0, e[0])
                else:
                    loose.add(obj)
        for obj in loose:
            self.size.pop(obj, None)
        self.size.update(header)
        self.n64_size = {}
        for f in self.n64_files.values():
            self.n64_size.update({obj: s for obj, (s, _) in f["sizes"].items()})
        self.externs = {}
        for f in self.pc_files.values():
            for name, e in f["externs"].items():
                if name not in self.externs or e[2] or (e[5] and not self.externs[name][5]):
                    self.externs[name] = e

    # -- One file: pair the uses of memory in its two views, and judge each.
    @staticmethod
    def keyed(sites: list, key) -> dict:
        """Each entry under its key and its number among those with that key."""
        seen, out = Counter(), {}
        for s in sites:
            k = key(s)
            seen[k] += 1
            out[k + (seen[k],)] = s
        return out

    def pair(self, n64: list, pc: list) -> tuple:
        """([(a use in the N64's view, the same use in the PC's, or None)], the PC's others): the same line, name, kind
        and function, with the same N64 offset if one has it, or else in the same order. What is left is paired without
        the name: a macro can give a place another name on the PC."""
        partner: dict = {}
        left = list(enumerate(pc))
        for key in (lambda s: (s[1], s[2], s[5], s[6], s[7]), lambda s: (s[1], s[2], s[5], s[6]),
                    lambda s: (s[1], s[5], s[6])):
            rest = [(i, s) for i, s in enumerate(n64) if i not in partner]
            theirs = self.keyed([q for _, q in left], key)
            place = {id(q): j for j, q in left}
            taken, number = set(), {id(s): i for i, s in rest}
            for k, s in self.keyed([s for _, s in rest], key).items():
                if k in theirs:
                    partner[number[id(s)]] = theirs[k]
                    taken.add(place[id(theirs[k])])
            left = [(j, q) for j, q in left if j not in taken]
        return [(s, partner.get(i)) for i, s in enumerate(n64)], [q for _, q in left]

    def _file(self, file: str) -> None:
        f4, f8 = self.n64_files[file], self.pc_files[file]
        b4, b8 = self.n64.base[file], self.pc.base[file]

        pairs, lonely = self.pair(f4["sites"], f8["sites"])
        for s, q in pairs:
            places = self.n64.points[s[0] + b4]
            if not places and not (q and self.pc.points[q[0] + b8]):
                self.no_object[file] += 1
            if q is None:
                self.no_partner[file] += 1
            if places:
                self._use(file, s, q, places, self.pc.points[q[0] + b8] if q else (), b4, b8)
        self.only_pc += len(lonely)
        for s, q in [(s, q) for s, q in pairs if q] + [(None, q) for q in lonely]:
            places = self.pc.points[q[0] + b8]
            self.widths.use(file, q, s)
            if s is None and not places:
                self.no_object[file] += 1
            known = self.n64.points[s[0] + b4] if s else ()
            if places:                        # what the PC's code reaches on the PC, its own view decides
                self._bounds(file, q, s, places, q[7], b4)
            else:
                self._bounds(file, q, s, known, s[7] if s else q[7], b4)
            here, there = self.addresses(known), self.addresses(places)
            wide = q[3] if s and q[3] > s[3] else 1       # (a byte of a number can be taken from the whole number)
            if here and there and not any(b <= a < b + wide for a in here for b in there):
                self.report("a", file, q[1], "", s[2] or "?", f"the PC reaches 0x{min(there):08X} here, the N64 "
                            f"0x{min(here):08X}")
            if s is None or not known:
                self._use(file, None, q, places, places, b4, b8)
            elif q[7] != s[7]:                # the PC goes through another name (a macro for a place inside an object):
                named = [p for p in places if p[0][0] == "g"]       # compared by the object that the PC names
                if named:
                    self._use(file, None, q, named, named, b4, b8)
            for obj, _ in places:
                if obj[0] == "S" and q[5] != "a":
                    self.report("e", file, q[1], self.record(obj[1]) or "", q[2] or "?",
                                "a handle is used as an address without SLOT_TO_PTR")
                    break
        for node, line, size, _ in f8["cuts"]:
            kept = [p for p in self.pc.points[node + b8] if p[0][0] != "S"]
            if kept:
                self.report("b", file, line, self.record(kept[0][0]) or "", "a cast",
                            f"an address ({self.show(kept[0][0])}) is cut to {plural(size, 'byte')}")
        for node, _, way, line, _ in f8["slots"]:
            places = self.pc.points[node + b8]
            if way == -1:
                plain = [p for p in places if p[0][0] != "S"]
                if plain and len(plain) == len(places) and not set(plain) <= self.in_handles:
                    self.report("e", file, line, self.record(plain[0][0]) or "", "SLOT_TO_PTR",
                                f"its argument is an address ({self.show(plain[0][0])}), not a handle")
            elif any(p[0][0] == "S" for p in places):
                self.report("e", file, line, "", "PTR_TO_SLOT", "its argument is a handle already")
        for a, _, amount in f8["add"]:
            for p in self.pc.points[a + b8]:
                if p[0][0] == "S":
                    self.report("e", file, 0, self.record(p[0][1]) or "", "arithmetic", "a handle is moved by "
                                f"{amount} bytes: turn it into a pointer first (port.h)")
                    break
        rows4 = self.keyed(f4["rows"], lambda r: (r[1], r[2]))
        rows8 = self.keyed(f8["rows"], lambda r: (r[1], r[2]))
        for k, r in rows4.items():
            if k in rows8:
                self._row(file, r, rows8[k], self.n64.points[r[0] + b4])
        for k, r in rows8.items():
            if k not in rows4:
                self._own_row(file, r, self.pc.points[r[0] + b8])
        for name in f8["uses"]:
            obj, offset = self.memory.name(name, True)
            record = self.record(obj)
            if obj[0] == "I":
                self.names_inside[record].add((name, file))
                self.report("a", file, 0, record, f"{record} {hexa(obj[2])}", f"{name} names a place inside the N64's "
                            "records; on the PC it is a variable of its own")
            elif obj[0] == "R" and (offset or name not in all_arrays(RECORDS[record])):
                self.names_inside[record].add((name, file))

    @staticmethod
    def addresses(places) -> set:
        """The N64 addresses of the places in variables, which a variable's name gives."""
        return {int(m.group(1), 16) + at for obj, at in places if obj[0] == "g" for m in [_SYMBOL.match(obj[1])] if m}

    def _use(self, file: str, s: list | None, q: list | None, places, pc_places, b4: int, b8: int) -> None:
        """One use of memory: s in the N64's view, q in the PC's (None where only the other view has it). places are
        the objects it reaches, with their N64 offsets."""
        _, line, _, width, kind, rw, _, shift, _, _, value, *_ = s or q
        seen, judged = set(), set()
        fits: dict = {}
        reached = {self.record(p[0]) or p[0] for p in pc_places}
        for obj, offset in places:
            record = self.record(obj)
            if q and reached and (record or obj) not in reached:
                continue                      # the PC's code reaches something else here
            if obj[0] == "I" or (obj[0] in "FSV" and record is None):
                continue
            row = RECORDS[record]["size"] if record else 0
            base = offset - shift
            field = offset % row if row else offset
            if record and (record, field) not in seen:
                seen.add((record, field))
                self.counts[record]["uses"] += 1
                t = self.types.get(record)
                wide = t and not t.problem and (t.field(field) or (0, 0, 0, 0))[3] == 8      # it can hold an address
                if s and width == 4 and kind != "d" and rw == "w" and field not in RECORDS[record]["fields"] \
                        and not wide \
                        and any(p[0][0] != "F" for p in self._stored(value, b4)):
                    self.missing[record].add((field, file))
            if q is None or rw == "b" or (record is None and obj[0] not in "gH"):
                continue
            if record and RECORDS[record]["rule"] == N64_LAYOUT:
                if (record, field) not in judged:
                    judged.add((record, field))
                    self._kept(file, s, q, record, field, pc_places, b4, b8)
                continue
            holds = (s is None or width == 4) and kind != "d" and q[4] != "d" and rw in "rw" \
                and any(p[0][0] != "V" for p in self.n64.holds((obj, offset)))
            if holds and 0 < q[3] < 8 and not self._handles(pc_places) and (record, field, "b") not in judged:
                judged.add((record, field, "b"))
                what = f"{record or self.show(obj)} {hexa(field)}"
                self.report("b", file, line, record or "", what, f"holds an address, {plural(q[3], 'byte')} wide here")
            t = self.types.get(record) if record else None
            if t and not t.problem:
                fits.setdefault(record, []).append((base, offset, row))
                continue
            if s and q[7] != shift:       # the PC starts from another name: its offset says nothing by itself
                continue
            if base % row == 0 and base < row if row else base == 0:
                # (one allocator's blocks can hold vertices or commands: only uses of the same width are compared)
                where = (record or self.show(obj), field, record or "", width if obj[0] == "H" and rw != "a" else 0)
                self.compare[where][("at", q[8])].add((file, line))
                if s and width in (4, 8) and q[3]:
                    self.compare[where][("wide", width, q[3])].add((file, line))
        for record, tries in fits.items():
            self._typed(file, s, q, record, tries, pc_places)

    def _stored(self, value, base: int) -> set:
        return self.n64.points[value[0] + base] if value and value[0] is not None else set()

    def _handles(self, places) -> bool:
        """Whether the PC keeps only handles in these places."""
        held = [p for place in places for p in self.pc.holds(place)]
        return bool(held) and all(p[0][0] == "S" for p in held)

    def _kept(self, file: str, s: list | None, q: list, record: str, field: int, pc_places, b4: int,
              b8: int) -> None:
        """A record that keeps the N64 layout: the same offset, the same width, and handles in its address fields."""
        _, line, _, width, kind, rw, _, shift, _, _, value, *_ = s or q
        what = f"{record} {hexa(field)}"
        address = field in RECORDS[record]["fields"]
        if q[8] != shift and not any(
                obj == ("R", record) and (offset - q[7] + q[8] - field) % RECORDS[record]["size"] == 0
                for obj, offset in pc_places):       # (the PC can start from another name of the same memory)
            self.report("d", file, line, record, what, f"at {hexa(field + q[8] - shift)} on the PC")
        if rw in "rw" and q[3] != (width if s else 4 if address else q[3]):
            self.report("d", file, line, record, what, f"{plural(q[3], 'byte')} wide on the PC, "
                        f"{width if s else 4} on the N64")
        if s is None:
            width = 4
            for f in RECORDS[record]["fields"]:
                if f < field < f + 4 or field < f < field + q[3]:
                    self.report("d", file, line, record, f"{record} {hexa(f)}", f"the PC code uses "
                                f"{plural(q[3], 'byte')} at {hexa(field)}, over a handle of 4")
        if not address or rw not in "rw" or width != 4:
            return
        if rw == "w" and q[10] and q[10][0] is not None:
            stored = self.pc.points[q[10][0] + b8]
            plain = [p for p in stored if p[0][0] != "S"]
            if plain:
                if q[3] == 4:
                    self.report("e", file, line, record, what, f"an address ({self.show(plain[0][0])}) is stored "
                                "without PTR_TO_SLOT")
            elif s and not stored and q[3] == 4 and q[10][1] is None and self._stored(value, b4):
                self.report("e", file, line, record, what, "the N64 stores an address here, and the PC's value is "
                            "no handle that this tool can follow")

    def _typed(self, file: str, s: list | None, q: list, record: str, tries: list, pc_places) -> None:
        """A record with a PC type: the place and width that the type gives the N64's field."""
        t, problems = self.types[record], []
        for base, offset, row in tries:
            field = offset % row
            inside, start = t.place(field), t.place(base % row)
            leaf = t.field(field)
            if inside is None or start is None:
                return
            want = offset // row * t.size + inside - (base // row * t.size + start)
            if q[8] != want and not any(
                    obj == ("R", record) and t.place((at - q[7]) % row) is not None
                    and (t.place((at - q[7]) % row) + q[8] - inside) % t.size == 0 for obj, at in pc_places):
                problems.append((field, f"at {hexa(inside + q[8] - want)} on the PC, where {t.name} has "
                                 f"{leaf[4]} at {hexa(leaf[2])}"))
            elif q[5] in "rw" and q[3] != leaf[3] and (s[3] == leaf[1] if s else leaf[5]):
                problems.append((field, f"{plural(q[3], 'byte')} wide on the PC, where {t.name}'s {leaf[4]} has "
                                 f"{leaf[3]}"))
            else:
                return
        field, text = problems[0]
        self.report("a", file, q[1], record, f"{record} {hexa(field)}", text)

    def _row(self, file: str, r: tuple, q: tuple, places) -> None:
        """A step from record to record."""
        line, size, on_pc, seen = r[1], r[3], q[3], set()
        for obj, _ in places:
            record = self.record(obj)
            if (record or obj) in seen or obj[0] in "FSV":
                continue
            seen.add(record or obj)
            if record is None:
                if size >= 8 or self.show(obj) in self.externs and self.externs[self.show(obj)][4] == "p":
                    self.compare_rows[(self.show(obj), size, "")][on_pc].add((file, line))
                continue
            row = RECORDS[record]["size"]
            if size % row:
                continue
            self.counts[record]["rows"] += 1
            t = self.types.get(record)
            want = row if RECORDS[record]["rule"] == N64_LAYOUT else t.size if t and not t.problem else None
            what = f"{record} row"
            if want is None:
                self.compare_rows[(record, row, record)][on_pc / (size // row)].add((file, line))
            elif on_pc != size // row * want:
                cls = "d" if RECORDS[record]["rule"] == N64_LAYOUT else "a"
                self.report(cls, file, line, record, what, f"steps by 0x{on_pc:X} bytes on the PC, not by "
                            f"0x{size // row * want:X}")

    def _own_row(self, file: str, r: tuple, places) -> None:
        """A step that only the PC's text has, at least as long as the record: it must be whole rows."""
        for record in {self.record(p[0]) for p in places if p[0][0] not in "FSVI"} - {None}:
            row, t = RECORDS[record]["size"], self.types.get(record)
            if RECORDS[record]["rule"] == PC_LAYOUT:
                row = t.size if t and not t.problem else 0
            if row and r[3] >= RECORDS[record]["size"] and r[3] % row:
                self.report("d" if RECORDS[record]["rule"] == N64_LAYOUT else "a", file, r[1], record, f"{record} row",
                            f"steps by 0x{r[3]:X} bytes in the PC's code, not by whole rows of 0x{row:X}")

    def _bounds(self, file: str, q: list, s: list | None, places, from_start: int, b4: int) -> None:
        """The PC's code against the size of the object on the PC."""
        _, line, _, width, _, rw, _, _, shift, moved, _, variable, _ = q
        if rw == "a":
            return
        out, many = [], Counter(p[0] for p in places)
        for obj, offset in places:
            if obj[0] not in "gHV" or many[obj] > 12:
                continue                  # (many offsets: a loop walks the address, and how far is not known)
            at = offset - from_start + shift
            size, end = self.size.get(obj), at + max(moved, 0) + max(width, 1)
            if obj[0] == "g" and len(many) == 1:
                self._beyond(file, line, obj, offset, size)
            if obj in self.heaps:
                pass                          # its record's rule says where each field is
            elif q[4] == "p" and width == 8:
                self.wide[obj][at + max(moved, 0)].add((file, line, offset))
            elif not moved:
                self.inside[obj][at].add((file, line, offset))
            if size is None or (end <= size and (at >= 0 or variable)):
                continue
            if s is not None and obj[0] == "H":   # (a local that overruns on the N64 reaches the next one on its stack)
                inside = self.n64_size.get(obj)
                if inside is None or offset < 0 or offset + max(s[9], 0) + max(s[3], 1) > inside:
                    continue              # the N64's code does the same there
            out.append((obj, (file, line, at, end)))
        blocks = {obj for obj, _ in places if obj[0] == "H"}
        for obj, use in out:              # code that serves several heap blocks is right if one of them is large enough
            if obj[0] != "H" or blocks <= {o for o, _ in out}:
                self.outside[obj].add(use)

    def _beyond(self, file: str, line: int, obj: tuple, offset: int, size: int | None) -> None:
        """A use through one variable's name that reaches, by its N64 address, another variable of the program."""
        m = _SYMBOL.match(obj[1])
        if not m or offset <= 0:
            return
        start = int(m.group(1), 16)
        hit = self.memory.record_at(start + offset)
        i = bisect.bisect_right(self.pc_symbols, start + offset) - 1
        if i < 0 or self.pc_symbols[i] <= start:
            return
        other = f"D_{self.pc_symbols[i]:08X}"
        e = self.externs.get(other)
        moved = hit or (e and e[5])
        if moved:
            self.report("c", file, line, hit[0] if hit else "", obj[1], f"reaches {other} by its N64 distance "
                        f"({hexa(offset)}); on the PC they are two variables, and {other} holds addresses")
        else:
            self.together[(obj[1], other)].add(file)

    def unlike(self, file: str, line: int, how: str, record: str, what: str, detail: str) -> None:
        known = len(self.compare_files[what.split(" ")[0] if record else what.rsplit(" ", 1)[0]])
        self.sites[(file, line, how)].append((bool(record), known, record, what, detail))

    def _outside(self) -> None:
        for obj, uses in self.outside.items():
            files = sorted({u[0] for u in uses})
            if obj[0] == "g" and not any(obj[1] in self.pc_files[f]["externs"] for f in files):
                # only files that get its address use it so, and no file declares it as large: the code is right if the
                # port's definition is large enough
                self.port_data.append((obj[1], self.size[obj], max(u[3] for u in uses), files))
                continue
            end, size = max(u[3] for u in uses), self.size[obj]
            start = min(u[2] for u in uses)
            how = f"used up to 0x{end:X}" if end > size else f"used from {hexa(start)}"
            text = f"has 0x{size:X} bytes on the PC, and is {how}"
            if obj in self.made:              # a local or a heap block: where it is made
                self.report("c", obj[1], self.made[obj], "", self.show(obj), f"{text} in {self.some(files)}")
                continue
            for u in uses:
                if u[0] == files[0]:
                    self.report("c", u[0], u[1], "", self.show(obj), text
                                + (f" (also in {self.some(files[1:])})" if files[1:] else ""))
        for obj, places in self.wide.items():
            starts = sorted(self.inside[obj])
            for at, uses in places.items():
                for other in starts[bisect.bisect_right(starts, at):bisect.bisect_left(starts, at + 8)]:
                    here = {o for _, _, o in uses}
                    there = [u for u in self.inside[obj][other] if u[2] - 4 in here or u[2] - 4 == at]
                    for file, line, _ in uses if there else ():
                        self.report("c", file, line, "", self.show(obj), f"the 8-byte address at {hexa(at)} covers "
                                    f"{hexa(other)}, which {short(there[0][0])} uses (line {there[0][1]})")

    def _disagreements(self) -> None:
        self.compare_files = defaultdict(set)       # object -> the files whose uses of it were compared
        for (what, *_), views in self.compare.items():
            self.compare_files[what].update(f for uses in views.values() for f, _ in uses)
        for (what, field, record, _), views in self.compare.items():
            places = {k[1]: {f for f, _ in v} for k, v in views.items() if k[0] == "at"}
            if len(places) > 1:
                usual = max(places, key=lambda p: (len(places[p]), p))
                for k, uses in views.items():
                    if k[0] == "at" and k[1] != usual:
                        for file, line in uses:
                            self.unlike(file, line, "at", record, f"{what} {hexa(field)}",
                                        f"at {hexa(k[1])} on the PC, at {hexa(usual)} in {self.those(places[usual])}")
            wide = defaultdict(dict)
            for k, uses in views.items():
                if k[0] == "wide":
                    wide[k[1]][k[2]] = uses
            for width, sizes in wide.items():
                if len(sizes) > 1:
                    usual = max(sizes, key=lambda w: (len({f for f, _ in sizes[w]}), w))
                    others = sorted({f for f, _ in sizes[usual]})
                    for size, uses in sizes.items():
                        if size != usual:
                            for file, line in uses:
                                self.unlike(file, line, "wide", record, f"{what} {hexa(field)}",
                                            f"{plural(size, 'byte')} wide on the PC, {usual} in {self.those(others)}")
        for (what, row, record), views in self.compare_rows.items():
            if len(views) > 1:
                files = {size: {f for f, _ in uses} for size, uses in views.items()}
                usual = max(files, key=lambda s: (len(files[s]), s))
                for size, uses in views.items():
                    if size != usual:
                        for file, line in uses:
                            self.unlike(file, line, "row", record, f"{what} row",
                                        f"steps by 0x{int(size):X} bytes on the PC, by 0x{int(usual):X} in "
                                        f"{self.those(files[usual])}")
        for (file, line, _), tries in self.sites.items():       # one finding for each place, not one for each object
            tries.sort(reverse=True)
            _, _, record, what, detail = tries[0]
            others = len({t[3] for t in tries}) - 1
            self.report("a", file, line, record, what, detail + (f"; {plural(others, 'other object')} too" if others
                                                                 else ""))
# ---------------------------------------------------------------------------------------------------------------------
# Mixed widths: the same bytes read or written in two widths
# ---------------------------------------------------------------------------------------------------------------------
class Widths:
    """Which values lie where, and how wide. A PC keeps a number's lowest byte first, the N64 its highest. Code that
    writes a place in one width and reads it in another gets other bits on a PC, and data that the port turns around
    from the ROM can only be right for one of the widths."""
    LONGEST = 0x14000         # no variable of the game is longer
    # The most small arrays (runs) that copies may give one object. A copy carries an object's runs to another object,
    # and with the copies of the set "boot" between save buffers, at many offsets each, the runs can grow without end
    # (to about 30,000 for one object, see _copied). Further runs are not followed, and the summary names the object.
    # On the set "match" no object has more than 24.
    MOST_RUNS = 2048

    def __init__(self, check: "Checker"):
        self.check = check
        self.units = defaultdict(lambda: defaultdict(list))      # object -> (offset, width, order) -> its uses
        # object -> (first offset, end, step, width, order) -> its uses, for small arrays that the code steps through
        self.runs = defaultdict(lambda: defaultdict(list))
        self.cut: dict = defaultdict(set)     # object -> the runs that copies would have given it beyond MOST_RUNS
        self.raw: list = []
        self.copies: list = []
        self.targets = sorted(set(check.memory.words.values()))      # where the addresses in the ROM's data point to

    def use(self, file: str, q: list, s: list | None) -> None:
        """One use of memory in the PC's view, with its partner in the N64's."""
        if q[5] not in "rw":
            return
        width = q[3]
        if width == 8 and q[4] == "i" and q[2] in ("w0", "w1"):
            return                            # a command (Gfx) of the PC's own layout, in a block beside other data
        if width == 8 and (q[4] == "p" or (q[4] == "i" and s is not None and s[3] == 4)):
            width = 4                         # an address: the places here are the N64's
        base, types = self.check.pc.base[file], self.check.types
        constant = q[10][1] if q[5] == "w" and q[10] else None
        for obj, offset in self.check.pc.points[q[0] + base]:
            t = types.get(self.check.record(obj))
            field = t and not t.problem and t.field(offset % RECORDS[self.check.record(obj)]["size"])
            narrow = width == 8 and field and field[1] == 4 and field[3] == 8       # an address in an integer's type
            self.raw.append((obj, offset, 4 if narrow else width, "", q[12], (file, q[1], q[5], q[2], constant)))

    def record(self, obj: tuple) -> str | None:
        return self.check.record(obj)

    def end(self, obj: tuple) -> int:
        """Where an object ends, as far as it is known (the N64's size)."""
        m = _SYMBOL.match(obj[1]) if obj[0] == "g" else None
        if m:
            start = int(m.group(1), 16)
            i = bisect.bisect_right(self.check.pc_symbols, start)
            following = self.check.pc_symbols[i] - start if i < len(self.check.pc_symbols) else self.LONGEST
            return min(following, self.LONGEST)
        return self.check.n64_size.get(obj) or self.LONGEST

    def _arrays(self) -> None:
        """For each object the arrays of records that the code steps through: (start, row, end), the longest rows
        first."""
        self.rows, self.from_stride = defaultdict(set), {}
        for file, f in self.check.pc_files.items():
            base = self.check.pc.base[file]
            for n, (node, size, limit) in enumerate(f["strides"]):
                places = self.from_stride[(file, n)] = defaultdict(list)
                for obj, offset in self.check.pc.points[node + base]:
                    if obj[0] in "FS":
                        continue
                    places[obj].append((offset, size, limit))
                    if size >= 8:
                        self.rows[obj].add((offset, size, offset + limit if limit else 0))
        for obj, rows in self.rows.items():
            record, end, kept = self.record(obj), self.end(obj), []
            longest = RECORDS[record]["size"] if record else max(r[1] for r in rows)
            for start, size, stop in sorted(rows, key=lambda r: (-r[1], r[0])):
                if record and size >= longest or size < longest and not stop:
                    continue                  # (an array in a record ends inside it, so its size must be known)
                kept.append((start % size if start < 0 else start, size, stop or end))
            self.rows[obj] = kept

    def fold(self, obj: tuple, offset: int) -> tuple:
        """(the offset in the first row of each array that it lies in, where the innermost row ends)"""
        record = self.record(obj)
        end = self.end(obj)
        if record:
            end = RECORDS[record]["size"]
            offset %= end
        rows = self.rows.get(obj, ())
        if offset < 0 and rows:               # a name before its table, whose rows are counted from a larger number
            offset %= rows[0][1]
        for start, size, stop in rows:
            if start <= offset < min(stop, end):
                offset = start + (offset - start) % size
                end = min(end, start + size)
        return offset, end

    def run(self, obj: tuple, offset: int, width: int, strides: list) -> tuple | None:
        """(first offset, end, step) of the small array that a use steps through."""
        at, end = self.fold(obj, offset)
        folded, runs = {r[:2] for r in self.rows.get(obj, ())}, []
        row = RECORDS[self.record(obj)]["size"] if self.record(obj) else self.LONGEST
        for start, size, limit in strides:
            if width <= size < row and (start, size) not in folded and start <= offset \
                    and not (limit and offset >= start + limit):
                last = min(at + start + limit - offset, end) if limit else end
                if not limit and obj[0] == "g" and _SYMBOL.match(obj[1]):     # data without a name follows
                    here = int(obj[1][2:], 16) + offset
                    i = bisect.bisect_right(self.targets, here)
                    last = min(last, at + self.targets[i] - here) if i < len(self.targets) else last
                runs.append((at, last, size))
        return min(runs, key=lambda r: r[2], default=None)

    def judge(self) -> None:
        self._arrays()
        for file, f in self.check.pc_files.items():
            for name in f["bit-fields"]:
                self.check.report("f", file, 0, "", name, "has bit-fields: the N64's compiler fills a unit from its "
                                  "highest bit, the PC's from the lowest. Use shifts and masks")
            base = self.check.pc.base[file]
            for node, line, name, width, rw, strides in f["big"]:
                for obj, offset in self.check.pc.points[node + base]:
                    self.raw.append((obj, offset, width, "big-endian", strides, (file, line, rw, name, None)))
            for place, offset, width, name, line in f["scalars"]:
                self.raw.append((place, offset, width, "", (), (file, line, "w", name, None)))
            for to, source, size, line in f["moves"]:
                for a in self.check.pc.points[to + base]:
                    for b in self.check.pc.points[source + base]:
                        if a[0][0] not in "FS" and b[0][0] not in "FS" and a != b:
                            self.copies.append((a, b, size, file, line))
        for obj, offset, width, order, strides, use in self.raw:
            if obj[0] in "FSI":
                continue
            mine = [s for n in strides for s in self.from_stride[(use[0], n)].get(obj, ())]
            key = self.record(obj)
            key = ("R", key) if key else obj
            run = self.run(obj, offset, width, mine)
            if run:
                self.runs[key][(*run, width, order)].append(use)
            else:
                self.units[key][(self.fold(obj, offset)[0], width, order)].append(use)
        self._copied()
        self._elements()
        self.found = defaultdict(list)        # (file, lines, width, order) -> (record, what, detail) of each object
        for obj, units in self.units.items():
            self._compare(obj, units)
        for (file, lines, _), objects in self.found.items():      # one finding for each place in the code
            record, what, detail = min(objects, key=lambda o: ("through the copy" in o[2], not o[0],
                                                               o[1].startswith("heap"), " in " in o[1], o[1]))
            if len(objects) > 1:
                detail += f"; {plural(len(objects) - 1, 'other object')} too"
            for line in lines:
                self.check.report("f", file, line, record, what, detail)

    def _elements(self) -> None:
        """The elements of the small arrays that share bytes with something else: with a unit of the object, or with
        the byte where another run begins that steps through the object another way (another width, order or step, or
        out of step with it). Each element becomes a unit with the run's uses.

        The work grows with the runs and the elements they get, not with the square of the runs: the places that an
        element can share bytes with are joined into ranges first, and the bytes where two runs meet come from one
        sorted pass (_meeting). A use that reaches a unit from several runs is kept once there: what _compare reports
        depends on which files and lines reach a place, and on the first copy that brings each file, not on how
        often."""
        for obj, runs in self.runs.items():
            units, more = self.units[obj], defaultdict(list)
            ranges: list = []                 # [first byte, end] of the places, joined where they touch
            for low, high in sorted([(o, o + w) for o, w, _ in units] + [(at, at + 1) for at in self._meeting(runs)]):
                if ranges and low <= ranges[-1][1]:
                    ranges[-1][1] = max(ranges[-1][1], high)
                else:
                    ranges.append([low, high])
            highs = [r[1] for r in ranges]
            for (first, end, step, width, order), uses in runs.items():
                found = {first}
                i = bisect.bisect_right(highs, first)         # the first range that ends after the run's first byte
                while i < len(ranges) and ranges[i][0] < end + width:
                    low, high = ranges[i]
                    n = max((low - first - width) // step + 1, 0)
                    while (at := first + n * step) < min(high, end):
                        found.add(at)
                        n += 1
                    i += 1
                for at in found:
                    more[(at, width, order)].append(uses)
            for k, lists in more.items():
                kept = dict.fromkeys(units[k])
                for uses in lists:
                    kept.update(dict.fromkeys(uses))
                units[k] = list(kept)

    @staticmethod
    def _meeting(runs) -> set:
        """The first offsets of the runs that begin where, or after, another run begins that differs from them: another
        width, order or step, or a first offset out of step with theirs. (Two runs that meet share the bytes from the
        later first offset on.) A run differs from every run but those of its own class: the same step, width and order,
        and a first offset with the same remainder by the step."""
        firsts = sorted(r[0] for r in runs)
        classes = defaultdict(list)
        for first, _, step, width, order in runs:
            classes[(step, width, order, first % step)].append(first)
        for v in classes.values():
            v.sort()
        return {first for first, _, step, width, order in runs
                if bisect.bisect_right(firsts, first)
                > bisect.bisect_right(classes[(step, width, order, first % step)], first)}

    def _copied(self) -> None:
        """A copied block holds the values of its source: what lies where goes along each copy, both ways.

        A copy that runs again carries only what its source got since its last run (log and done below): what it
        carried before is in its copy already, so the result is the same as carrying everything again, without the
        time that grows with the size of the objects times the number of runs (minutes on the set "boot")."""
        links = set()
        for (a, at), (b, there), size, file, line in self.copies:
            ka, kb = ((("R", r) if (r := self.record(o)) else o) for o in (a, b))
            (at, enda), (there, endb) = self.fold(a, at), self.fold(b, there)
            size = min(size or self.LONGEST, max(enda - at, endb - there))
            if (ka, at) != (kb, there):
                links.add((ka, at, kb, there, size, a, b, file, line))
        queue = deque(links)
        by_source = defaultdict(set)
        for n in links:
            by_source[n[0]].add(n)
            by_source[n[2]].add(n)
        waiting = set(links)
        log = {"units": {k: list(v) for k, v in self.units.items()},    # each object's units and runs, in the order
               "runs": {k: list(v) for k, v in self.runs.items()}}      # they came
        done: dict = {}                   # (copy, direction, "units" or "runs") -> how many of its source it carried

        def fresh(n: tuple, direction: int, kind: str, k1: tuple) -> list:
            """What object k1 got since copy n last carried it this way, with its uses."""
            got = log[kind].get(k1)
            if not got:                   # (and no entry made for k1 in self.units or self.runs)
                return []
            first = done.get((n, direction, kind), 0)
            done[(n, direction, kind)] = len(got)
            table = getattr(self, kind)[k1]
            return [(key, table[key]) for key in got[first:]]

        while queue:
            n = queue.popleft()
            waiting.discard(n)
            ka, at, kb, there, size, a, b, file, line = n
            for direction, (k1, o1, k2, o2, obj) in enumerate(((ka, at, kb, there, b), (kb, there, ka, at, a))):
                grown = False
                for (offset, width, order), uses in fresh(n, direction, "units", k1):
                    if not o1 <= offset < o1 + size:
                        continue
                    key = (self.fold(obj, o2 + offset - o1)[0], width, order)
                    if key not in self.units[k2]:
                        self.units[k2][key] = [(*u, (file, line)) if len(u) == 5 else u for u in uses]
                        log["units"].setdefault(k2, []).append(key)
                        grown = True
                for (first, end, step, width, order), uses in fresh(n, direction, "runs", k1):
                    if first >= o1 + size or end <= o1:
                        continue
                    if first < o1:
                        first += -(-(o1 - first) // step) * step
                    at, row_end = self.fold(obj, o2 + first - o1)
                    # The end moves with the first offset: folded into the same row, no further than the row's end,
                    # and no further than the copied bytes. Before 2026-12-16 the end stayed where it was while fold()
                    # moved the first offset into the first row, so a run reached far past its row: further copies cut
                    # it into runs that differed only in their end (on the set "boot" past 40 GB of memory), and
                    # elements outside the copied bytes were carried on (three false alarms of func_80023E9C.c,
                    # "linked +0x18", "+0x1A" and "+0x1B", that port/layouts_allow.txt listed).
                    key = (at, min(at + min(end, o1 + size) - first, row_end), step, width, order)
                    if key not in self.runs[k2] and key[0] < key[1]:
                        if len(self.runs[k2]) >= self.MOST_RUNS:
                            self.cut[k2].add(key)
                            continue
                        self.runs[k2][key] = [(*u, (file, line)) if len(u) == 5 else u for u in uses]
                        log["runs"].setdefault(k2, []).append(key)
                        grown = True
                if grown:
                    for other in by_source[k2]:
                        if other not in waiting:
                            waiting.add(other)
                            queue.append(other)

    @staticmethod
    def same_bytes(width: int, constant: int | None) -> bool:
        """Whether a number has the same byte everywhere, as 0 and -1 have: it is the same in both byte orders."""
        if constant is None:
            return False
        return len(set((constant & (1 << 8 * width) - 1).to_bytes(width, "little"))) == 1

    def _compare(self, obj: tuple, units: dict) -> None:
        groups, end = [], None
        for k in sorted(units):                # places that share bytes, directly or through a third
            if end is None or k[0] >= end:
                groups.append([])
                end = k[0]
            groups[-1].append(k)
            end = max(end, k[0] + k[1])
        found: dict = defaultdict(dict)       # (file, lines, width, order) -> place -> (the other places, through)
        for group in groups:
            files = defaultdict(set)          # (width, order) -> the files that use it
            for k in group:
                files[k[1:]].update(u[0] for u in units[k] if not self.same_bytes(k[1], u[4]))
            usual = max(files, key=lambda w: (len(files[w]), w))
            # the places of the usual width and order, by offset: only those from k's offset minus that width to k's end
            # can share bytes with k (a search, not a pass over the whole group for each place in it)
            same = [o for o in group if o[1:] == usual]
            lows = [o[0] for o in same]
            for k in group:
                near = same[bisect.bisect_right(lows, k[0] - usual[0]):bisect.bisect_left(lows, k[0] + k[1])]
                against = [o for o in near if o != k and self.clash(k, o)]
                if not against:
                    continue
                # a number whose bytes are all the same is right for every smaller part of its place
                inside = all(o[0] <= k[0] and k[0] + k[1] <= o[0] + o[1] for o in against)
                around = all(k[0] <= o[0] and o[0] + o[1] <= k[0] + k[1] for o in against)
                # whether the places against k have a use that counts here, and one that no copy brought (direct)
                others = direct = False
                for u in (u for o in against for u in units[o] if not (inside and self.same_bytes(o[1], u[4]))):
                    others = True
                    if len(u) == 5:
                        direct = True
                        break
                lines = defaultdict(set)
                through: dict = {}
                for file, line, _, _, constant, *copied in units[k]:
                    if not others or around and self.same_bytes(k[1], constant):
                        continue
                    if direct or not copied:  # (both came here through copies: reported where they come from)
                        lines[file].add(line)
                        through.setdefault(file, copied)
                for file, its in lines.items():
                    found[(file, frozenset(its), k[1:])][k[0]] = (against, through[file])
        for (file, lines, (width, order)), places in found.items():
            first, last = min(places), max(places)
            against, copied = places[first]
            theirs = sorted({u[0] for o in against for u in units[o]})
            _, other, other_order = against[0]
            detail = (f"{plural(width, 'byte')} wide{' ' + order if order else ''} here, {other}"
                      f"{' ' + other_order if other_order else ''} at " + " and ".join(hexa(o[0]) for o in against[:4])
                      + (" and more" if len(against) > 4 else "") + f" in {self.check.those(theirs)}"
                      + (f", through the copy in {short(copied[0][0])}:{copied[0][1]}" if copied else ""))
            self.found[(file, lines, (width, order))].append((
                obj[1] if obj[0] == "R" else "",
                f"{self.check.show(obj)} {hexa(first)}" + (f" to {hexa(last)}" if last > first else ""), detail))

    @staticmethod
    def clash(a: tuple, b: tuple) -> bool:
        """Whether two places share bytes and give them another order: two parts of data that stays big-endian, and a
        byte of it, agree."""
        if a[0] >= b[0] + b[1] or b[0] >= a[0] + a[1]:
            return False
        return not (a[2] and (b[2] or b[1] == 1) or b[2] and a[1] == 1)
# ---------------------------------------------------------------------------------------------------------------------
# The allow file, the report and the summary
# ---------------------------------------------------------------------------------------------------------------------
def read_allow(path: Path) -> dict:
    """(file, what, class) -> (line number in the allow file, reason)."""
    if not path.is_file():
        raise Failure(f"{path}: no such allow file")
    allow = {}
    for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        parts = [p.strip() for p in line.split("\t", 3)]
        if len(parts) != 4 or not parts[3] or not parts[0].endswith(".c") or parts[2] not in CLASSES:
            raise Failure(f"{path}:{n}: expected FILE, what (\"man +0x310\"), the class ({', '.join(CLASSES)}) and a "
                          "reason, separated by tabs")
        allow[(parts[0] if parts[0].startswith("src/") else f"src/{parts[0]}", parts[1], parts[2])] = (n, parts[3])
    return allow


def line_list(lines: set) -> str:
    """'12-14, 20': the lines of one finding (0: the whole file)."""
    out, run = [], []
    for n in sorted(lines - {0}) + [None]:
        if run and n == run[-1] + 1 if n is not None and run else False:
            run.append(n)
            continue
        if run:
            out.append(str(run[0]) if len(run) == 1 else f"{run[0]}-{run[-1]}")
        run = [n]
    return ",".join(out)


def findings(check: Checker) -> list:
    """The findings as rows, sorted: one for each file, object and kind."""
    return sorted(({"file": file, "lines": line_list(lines), "class": cls, "record": record, "what": what,
                    "detail": detail} for (cls, file, what, detail), (record, lines) in check.found.items()),
                  key=lambda r: (r["file"], r["what"], r["class"], r["detail"]))


# ---------------------------------------------------------------------------------------------------------------------
# 64-bit Windows (--llp64)
# ---------------------------------------------------------------------------------------------------------------------
# On 64-bit Windows a long has 4 bytes (LLP64), on 64-bit Linux 8 (LP64); every other type the game's PC code uses has
# the same size on both. This tool reads the files for Linux and takes a long for an integer as wide as an address,
# which on Linux is right for every long the files have: those of size_t, uintptr_t (uptr), intptr_t, ptrdiff_t and
# int64_t, which the C library defines as long. On 64-bit Windows those types have 8 bytes too, so the checks above hold
# for it unchanged, as long as no file names a long of its own. --llp64 makes sure of that: it reads each file as the
# preprocessor gives it for 64-bit Windows (clang's own stddef.h and stdint.h, the only headers of the game's), and every
# long written in the game's text (not long long, not long double), in a declaration, a cast or a sizeof, is a finding
# of class w. A string or a character constant is no such text.
WINDOWS_TARGET = "--target=x86_64-pc-windows-msvc"
_LONG = re.compile(r"(?<![\w])long(?![\w])")
_LITERAL = re.compile(r'"(?:[^"\\\n]|\\.)*"|\'(?:[^\'\\\n]|\\.)*\'')
_LINE_MARK = re.compile(r'^# (\d+) "([^"]*)"')


def windows_longs(job: tuple) -> list:
    """The lines of one file, and of the game's headers it includes, that name a long, as (file, line, text)."""
    clang, root, rel = job
    proc = subprocess.run([clang, WINDOWS_TARGET, *READ_FLAGS, "-E", rel], cwd=root, capture_output=True)
    if proc.returncode != 0:
        return [(rel, 0, "clang cannot preprocess it for 64-bit Windows: "
                 + proc.stderr.decode("utf-8", "replace")[-300:])]
    found, where, line = [], rel, 0
    for text in proc.stdout.decode("utf-8", "replace").splitlines():
        mark = _LINE_MARK.match(text)
        if mark:
            line, where = int(mark.group(1)), mark.group(2)
            continue
        code = _LITERAL.sub(" ", text)
        if not os.path.isabs(where) and not where.startswith("<"):
            for m in _LONG.finditer(code):
                after = code[m.end():].lstrip()
                before = code[:m.start()].rstrip()
                if not after.startswith(("long", "double")) and not before.endswith("long"):
                    found.append((where, line, text.strip()[:80]))
                    break
        line += 1
    return found


def windows_long_rows(clang: str, root: Path, files: list, jobs: int) -> list:
    """The findings of class w for the file set (each header line once)."""
    job = [(clang, str(root), f) for f in files]
    with ProcessPoolExecutor(max_workers=max(1, jobs)) as pool:
        lists = list(pool.map(windows_longs, job, chunksize=8))
    seen = set()
    rows = []
    for where, line, text in (x for found in lists for x in found):
        if (where, line) in seen:
            continue
        seen.add((where, line))
        rows.append({"file": where, "lines": str(line) if line else "", "class": "w", "record": "",
                     "what": "long", "detail": f"a long, 4 bytes on 64-bit Windows: {text}"})
    return rows


def read_files(clang: str, root: Path, files: list, jobs: int) -> list:
    job = [(clang, str(root), f) for f in files]
    if len(files) < 4:
        return [x for j in job for x in read_file(j)]
    with ProcessPoolExecutor(max_workers=max(1, jobs)) as pool:
        return [x for pair in pool.map(read_file, job, chunksize=8) for x in pair]


def unreadable(facts: list) -> None:
    failed = [f for f in facts if "failed" in f]
    if failed:
        raise Failure("clang gave no syntax tree for " + ", ".join(sorted({f["file"] for f in failed})) + ":\n"
                      + failed[0]["failed"])


def chosen(root: Path, names: list, file_set: list) -> set:
    """--only's files, as paths from the decompilation's folder."""
    out = set()
    for p in names:
        rel = Path(p)
        if rel.is_absolute():
            if root not in rel.resolve().parents:
                raise Failure(f"--only: {p} is not in {root}")
            rel = rel.resolve().relative_to(root)
        out.add(rel.as_posix() if rel.as_posix().startswith("src/") else f"src/{rel.as_posix()}")
    if out - set(file_set):
        raise Failure("--only: not in the file set: " + ", ".join(sorted(out - set(file_set))))
    return out


# The file lists in a finding's detail ("14 files (func_800E6424, func_8011C9CC and 12 more)") and its last words
# about other objects: what one memory configuration of the set "boot" gives otherwise than another for the same place.
_FILE_LIST = re.compile(r"\b\d+ files? \([^()]*\)")
_OTHER_OBJECTS = re.compile(r"; \d+ other objects? too$")


def same_place(row: dict) -> tuple:
    """A finding's key, for counting the findings of several memory configurations once: the file, lines, class and
    what, and the detail without its lists of files. (A file of the main program, or of overlay 1, is checked in
    several configurations, and the files beside it differ in each, so the detail can list other files for the same
    place in the code.)"""
    detail = _OTHER_OBJECTS.sub("", _FILE_LIST.sub("(files)", row["detail"]))
    return row["file"], row["lines"], row["class"], row["what"], detail


def summary_of(check: Checker) -> SimpleNamespace:
    """What print_summary and --tsv need of a Checker. The Checker itself, with its two solved views of the program,
    is the largest part of this tool's memory: run() lets it go once its findings and this summary are made."""
    return SimpleNamespace(
        n64_files=len(check.n64_files), only_pc=check.only_pc, no_object=dict(check.no_object),
        no_partner=sum(check.no_partner.values()), counts=check.counts, types=check.types, missing=check.missing,
        names_inside=check.names_inside, together=check.together, port_data=check.port_data,
        unknown=len(check.n64.unknown), full=sorted({check.n64.show_node(n) for n, _ in check.n64.full}),
        cut={obj: len(runs) for obj, runs in check.widths.cut.items()})


def print_summary(a, check: SimpleNamespace, facts: list, rows: list, took: float) -> None:
    """The summary of one memory configuration; check is summary_of() a Checker."""
    files = check.n64_files
    uses = sum(len(f["sites"]) for f in facts if not f["pc"]) + check.only_pc
    lost = sum(check.no_object.values())
    print(f"port_layouts: set {a.set}: {plural(files, 'file')} read in the N64's and the PC's view; {uses} uses of "
          f"memory, {uses - lost} of them followed to an object; {check.no_partner} only in the N64's "
          f"code and {check.only_pc} only in the PC's ({took:.0f} s)")
    table = defaultdict(Counter)
    for r in rows:
        table[r["record"]][r["class"]] += 1
    width = max(len(n) for n in [*RECORDS, "(other objects)"]) + 2
    print("  " + "record".ljust(width) + "uses".rjust(7) + "rows".rjust(6)
          + "".join(c.rjust(6) for c in CLASSES) + "  files  rule on the PC")
    for name in [*RECORDS, ""]:
        r = RECORDS.get(name)
        counts = table[name]
        affected = {x["file"] for x in rows if x["record"] == name}
        if r is None:
            rule = "variables and heap blocks outside RECORDS"
        elif r["rule"] == N64_LAYOUT:
            rule = r["rule"]
        else:
            t = check.types.get(name)
            rule = (f"{t.name}, 0x{t.size:X} bytes" if t and not t.problem else
                    "no PC type to check against: the files are compared with each other" if not t else
                    f"files compared with each other: {t.problem}")
        print("  " + (name or "(other objects)").ljust(width) + str(check.counts[name]["uses"] if r else "").rjust(7)
              + str(check.counts[name]["rows"] if r else "").rjust(6)
              + "".join(str(counts[c] or "").rjust(6) for c in CLASSES) + str(len(affected) or "").rjust(7)
              + "  " + rule)
    print("  classes: " + "; ".join(f"{k} {v}" for k, v in CLASSES.items()))
    for name, fields in sorted(check.missing.items()):
        known = defaultdict(set)
        for field, file in fields:
            known[field].add(short(file))
        print(f"  {name}: an address is stored in a field that RECORDS does not name: "
              + "; ".join(f"{hexa(f)} ({', '.join(sorted(w)[:3])})" for f, w in sorted(known.items())))
    for name, inside in sorted(check.names_inside.items()):
        if RECORDS[name]["rule"] == N64_LAYOUT:
            symbols = sorted({s for s, _ in inside})
            print(f"  {name}: {plural(len(symbols), 'variable')} in {plural(len({f for _, f in inside}), 'file')} name "
                  f"places inside the records; the port must give them the record's memory: {', '.join(symbols)}")
    if check.together:
        print(f"  {plural(len(check.together), 'pair')} of variables without addresses are reached from each other by "
              f"their N64 distance; the port must keep each pair together (--tsv lists them)")
    if check.port_data:
        print(f"  {plural(len(check.port_data), 'variable')} passed by address to code that uses more than the files "
              "declare; the port must define the whole tables (used, as far as this tool sees, and declared bytes): "
              + ", ".join(f"{name} 0x{need:X}/0x{size:X}" for name, size, need, _ in sorted(check.port_data)))
    errors = sorted({f["file"] for f in facts if f["errors"]})
    print(f"  read, but with compile errors, so that parts can be missing: {', '.join(errors) or 'none'}")
    print(f"  not followed: the heap's own code ({HEAP}, {FREE}); what "
          f"{plural(check.unknown, 'function')} outside the set do with the addresses they get")
    if lost:
        worst = sorted(check.no_object.items(), key=lambda x: (-x[1], x[0]))
        print(f"  uses whose object is not known (nothing in the set passes an address there): {lost} in "
              f"{plural(len(worst), 'file')}: " + ", ".join(f"{short(f)} {n}" for f, n in worst))
    if check.full:
        print(f"  addresses that a loop moves through more than {MOST_OFFSETS} places, followed only so far: in "
              + ", ".join(check.full))
    if check.cut:
        print(f"  objects that copies give more than {Widths.MOST_RUNS} small arrays (runs), followed only so far "
              "(class f can miss a mixed width in them): " + ", ".join(
                  f"{Checker.show(obj)} ({Widths.MOST_RUNS} kept, {n} more not followed)"
                  for obj, n in sorted(check.cut.items(), key=lambda x: (-x[1], str(x[0])))))


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 epilog="Exit status: 0 no finding, apart from those the allow file lists; 1 a "
                                        "finding; 2 the tool cannot run. How it works: the comment at the top of "
                                        "tools/port_layouts.py and docs/port.md.")
    ap.add_argument("--decomp", type=Path, default=Path(__file__).resolve().parent.parent,
                    help="the decompilation's folder (default: %(default)s)")
    ap.add_argument("--set", default="match", metavar="NAME",
                    help="the program, as in tools/port_filelist.py --set (default: %(default)s)")
    ap.add_argument("--files-from", type=Path, metavar="LIST", help="read the file set from LIST, one path per line")
    ap.add_argument("--record", action="append", default=[], metavar="NAME", choices=[*RECORDS, "other"],
                    help="report only this record (repeatable; 'other': the objects outside RECORDS): "
                         + ", ".join(RECORDS))
    ap.add_argument("--only", nargs="+", default=[], metavar="FILE", help="report only what these files do")
    ap.add_argument("--allow", type=Path, metavar="FILE",
                    help="findings that wait for a later step: FILE, what, class, reason, separated by tabs")
    ap.add_argument("--tsv", type=Path, metavar="FILE", help="write every finding to FILE")
    ap.add_argument("--quiet", action="store_true", help="print the summary only, not each finding")
    ap.add_argument("--clang", default="clang", help="the clang to run (default: %(default)s)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1,
                    help="files read at a time (default: the number of CPU threads, %(default)s here)")
    ap.add_argument("--llp64", action="store_true",
                    help="also for 64-bit Windows, where a long has 4 bytes (LLP64): every long the files name")
    ap.add_argument("--self-test", action="store_true",
                    help="check the tool itself: planted mistakes in a copy of the files, each of which must be found")
    a = ap.parse_args()
    try:
        return self_test(a) if a.self_test else run(a)
    except Failure as e:
        print(f"port_layouts: error: {e}", file=sys.stderr)
    except KeyboardInterrupt:
        print("port_layouts: stopped before it finished", file=sys.stderr)
    except Exception:  # a fault in this tool: exit status 2, not the 1 of a finding
        traceback.print_exc()
        print("port_layouts: error: the error above is a fault in tools/port_layouts.py itself, or an input it cannot "
              "read", file=sys.stderr)
    return 2


def prepare(a, root: Path) -> tuple:
    port_calls.same_flags(root)
    decomp = port_calls.Decomp(root, a.set)
    clang = shutil.which(a.clang)
    if clang is None:
        raise Failure(f"{a.clang}: not found (name another with --clang)")
    return decomp, clang


def run(a) -> int:
    start = time.monotonic()
    root = a.decomp.resolve()
    if a.tsv is not None and (root in a.tsv.resolve().parents) and not ignored_by_git(root, a.tsv.resolve()):
        raise Failure(f"--tsv {a.tsv}: the file must lie outside the decompilation {root}, or in a folder of it that "
                      "git ignores (notes/)")
    decomp, clang = prepare(a, root)
    allow = read_allow(a.allow) if a.allow else {}
    file_set = port_calls.read_file_set(root, a.files_from, a.set)
    only = chosen(root, a.only, file_set)
    facts = read_files(clang, root, file_set, a.jobs)
    unreadable(facts)
    types = header_types(clang, root, RECORDS)
    configurations = decomp.memory_configurations()
    parts = []                            # (the configuration's overlays, its summary, its facts, its findings)
    if len(configurations) == 1:
        check = Checker(facts, decomp, types)
        rows = findings(check)
        whole = summary_of(check)
        together, port_data = whole.together, whole.port_data
        del check
    else:
        # Overlays that are never in memory together put their data at the same addresses (overlays 3, 4 and 5 in the
        # set "boot"), and this tool keys the ROM's data by address. So it checks each memory configuration on its
        # own: the main program's files with those of overlays that can be loaded together (a file of the main program
        # that MAIN_VIEWS gives a view, only with the overlays of its view). A finding counts once, also when two
        # configurations give it at the same place with other files in its detail (same_place()).
        rows, seen, merged = [], {}, 0
        for overlays in configurations:
            began = time.monotonic()
            part = port_calls.Decomp(root, a.set, False, overlays)
            mine = [f for f in facts if part.runs_in(f["file"], overlays)]
            check = Checker(mine, part, types)
            found = findings(check)
            summary = summary_of(check)
            summary.took = time.monotonic() - began
            parts.append((overlays, summary, mine, found))
            del check                     # only its summary is kept (summary_of)
            for r in found:
                key = same_place(r)
                if key not in seen:
                    seen[key] = {r["detail"]}
                    rows.append(r)
                elif r["detail"] not in seen[key]:
                    seen[key].add(r["detail"])
                    merged += 1           # (the files in its detail differ; the first configuration's are kept)
        rows.sort(key=lambda r: (r["file"], r["what"], r["class"], r["detail"]))
        together, port_data = defaultdict(set), set()        # for --tsv: those of every configuration
        for _, summary, _, _ in parts:
            for pair, files in summary.together.items():
                together[pair] |= set(files)
            port_data |= {(name, size, need, tuple(files)) for name, size, need, files in summary.port_data}
    if a.llp64:
        rows += windows_long_rows(clang, root, file_set, a.jobs)
        rows.sort(key=lambda r: (r["file"], r["what"], r["class"], r["detail"]))
    used = set()
    for r in rows:
        key = (r["file"], r["what"], r["class"])
        if key in allow:
            r["allowed"] = allow[key][1]
            used.add(key)
    wanted = [r for r in rows if (not only or r["file"] in only)
              and (not a.record or (r["record"] or "other") in a.record)]
    shown = [r for r in wanted if not r.get("allowed")]
    if a.tsv:
        together = [{"file": " ".join(sorted(files)), "class": "note", "what": f"{x} {y}",
                     "detail": "the port must keep these two variables at their N64 distance"}
                    for (x, y), files in sorted(together.items())]
        together += [{"file": " ".join(files), "class": "port data", "what": name, "detail": f"used up to 0x{need:X} "
                      f"or further, declared with 0x{size:X} bytes: the port must define the whole table"}
                     for name, size, need, files in sorted(port_data)]
        port_calls.write_tsv(a.tsv, [(k, k) for k in ("file", "lines", "class", "record", "what", "detail", "allowed")],
                             wanted + together)
    if not a.quiet:
        for r in shown:
            print(f"{r['file']}{':' if r['lines'] else ''}{r['lines']}: {r['class']}: {r['what']}: {r['detail']}")
    if not parts:
        print_summary(a, whole, facts, rows, time.monotonic() - start)
    for n, (overlays, summary, mine, found) in enumerate(parts, 1):
        print(f"port_layouts: set {a.set}, memory configuration {n} of {len(parts)}: the main program with "
              f"{' and '.join(f'overlay {ov}' for ov in overlays)} (the time below is this configuration's own)")
        print_summary(a, summary, mine, found, summary.took)
    if parts:
        print(f"port_layouts: set {a.set}: {plural(len(rows), 'finding')} in the {len(parts)} memory configurations "
              f"together (one that two of them give counts once, also when its detail lists other files: {merged} "
              f"such not counted again), in {plural(len({r['file'] for r in rows}), 'file')} "
              f"({time.monotonic() - start:.0f} s in all)")
    if a.allow:
        stale = [(n, key) for key, (n, _) in allow.items() if key not in used]
        print(f"  allowed by {a.allow}: {plural(sum(1 for r in rows if r.get('allowed')), 'finding')}; its "
              f"entries that match nothing: {len(stale)}")
        for n, key in sorted(stale):
            print(f"{a.allow}:{n}: no finding of class {key[2]} for {key[1]} in {key[0]}", file=sys.stderr)
    limits = "".join([f", in {plural(len(only), 'file')}" if only else "",
                      f", of {', '.join(a.record)}" if a.record else ""])
    print(f"  findings (not allowed{limits}): {len(shown)} in {plural(len({r['file'] for r in shown}), 'file')}")
    return 1 if shown else 0


# ---------------------------------------------------------------------------------------------------------------------
# --self-test: the negative controls
# ---------------------------------------------------------------------------------------------------------------------
# Each control changes one file of a copy, or adds one, and names the findings that must then appear: (class, what the
# finding's text must hold). "clean" names functions of an added file whose code is right: nothing may be found there.
CONTROL = "src/ovl4/func_80FFFF00.c"          # an added file, named as overlay 4's are
CONTROLS = [
    {"title": "a macro for a name inside an object has another place", "file": "src/ovl4/func_80120560.c",
     "replace": ("(D_800A1130 + 0x30)", "(D_800A1130 + 0x34)"),
     "expect": [("a", "0x800A1164 here, the N64 0x800A1160")]},
    {"title": "a macro for a name before a table has another distance", "file": "src/ovl4/func_801199F0.c",
     "replace": ("(uptr)D_800A3DC0 - 0x244C", "(uptr)D_800A3DC0 - 0x2448"),
     "expect": [("a", "0x800A3DDC here, the N64 0x800A3DD8")]},
    {"title": "a file steps through SpritePair records by the N64's 8 bytes", "file": CONTROL,
     "add": """#include "common.h"
typedef struct { s32 unk0; s32 unk4; } Image;
extern Image D_80088AB8[];
void func_80010120(void *);
void func_80FFFF00(void) {
    s32 i;
    for (i = 0; i < 2; i++) {
        func_80010120(&D_80088AB8[i]);
    }
}
""", "expect": [("a", "pair row")]},
    {"title": "a struct with an address, where the other files have numbers", "file": CONTROL,
     "add": """#include "common.h"
typedef struct { u8 pad0[0x28]; void *unk28; s32 unk2C; u8 pad30[8]; } Pad;
extern Pad D_80159518[];
void func_80FFFF00(void) {
    D_80159518[0].unk2C = 1;
}
""", "expect": [("a", "D_80159518 +0x2C")]},
    {"title": "an address is read through an s32", "file": CONTROL, "add": """#include "common.h"
typedef struct { s32 tex; s32 pal; } View;
extern View D_80088AB8[];
s32 func_80FFFF00(void) {
    return D_80088AB8[0].tex;
}
void *func_80FFFF04(void) {
#ifdef TARGET_PC
    return ((SpritePair *)D_80088AB8)[0].tex;
#else
    return (void *)D_80088AB8[0].tex;
#endif
}
""", "expect": [("b", "pair +0x0")], "clean": ("func_80FFFF04",)},
    {"title": "a pointer is cast to 4 bytes", "file": CONTROL, "add": """#include "common.h"
extern u8 D_8009FE70[];
s32 D_80FFFF80;
void func_80FFFF00(void) {
    D_80FFFF80 = (s32)(uptr)D_8009FE70;
}
""", "expect": [("b", "a cast")]},
    {"title": "a heap block has room for the N64's commands only", "file": "src/main/func_80021F38.c",
     "replace": ("func_800007D4(0x18 * sizeof(Gfx))", "func_800007D4(0xC0)"), "expect": [("c", "0xC0 bytes")]},
    {"title": "a record is reached through the variable before it", "file": CONTROL, "add": """#include "common.h"
extern char D_80069F00[];
s32 func_80FFFF00(void) {
    return *(s32 *)(D_80069F00 + 0x34);
}
""", "expect": [("c", "reaches D_80069F20")]},
    {"title": "a file reads the man with an address before the field, and a larger row", "file": CONTROL,
     "add": """#include "common.h"
typedef struct { u8 pad0[0x2C4]; void *unk2C4; u8 pad2C8[0x40]; s32 unk308; u8 pad30C[0x4C]; } Man;
extern Man D_80159990[];
s32 func_80FFFF00(s32 i) {
    return D_80159990[i].unk308;
}
""", "expect": [("d", "man +0x308"), ("d", "man row")]},
    {"title": "a whole address in a handle's place", "file": CONTROL, "add": """#include "common.h"
typedef struct { u8 pad0[0x310]; void *unk310; } Man;
extern u8 D_80159990[];
void *func_80FFFF00(void) {
    return ((Man *)D_80159990)->unk310;
}
""", "expect": [("d", "man +0x310")]},
    {"title": "handles stored and used without the macros", "file": CONTROL, "add": """#include "common.h"
typedef struct { u8 pad0[0x2E4]; u32 unk2E4; u8 pad2E8[0x5C]; u32 unk344; u8 pad348[0x10]; } Man;
extern Man D_80159990[];
extern u8 D_801590E0[], D_8009FE70[];
void func_80FFFF00(void) {
    D_80159990[0].unk2E4 = (u32)(uptr)D_8009FE70;
}
u8 func_80FFFF04(void) {
    D_80159990[0].unk344 = PTR_TO_SLOT(D_801590E0);
    return *(u8 *)(uptr)D_80159990[0].unk344;
}
u8 func_80FFFF08(void) {
    D_80159990[0].unk344 = PTR_TO_SLOT(D_801590E0);
    return *(u8 *)SLOT_TO_PTR(D_80159990[0].unk344);
}
""", "expect": [("e", "stored without PTR_TO_SLOT"), ("e", "used as an address without SLOT_TO_PTR")],
     "clean": ("func_80FFFF08",)},
    {"title": "two 16-bit fields that other files write are read as one number", "file": CONTROL,
     "add": """#include "common.h"
typedef struct { u8 pad0[0x80]; s32 unk80; u16 unk84; u16 unk86; u8 pad88[0x2D0]; } Man;
extern Man D_80159990[];
s32 func_80FFFF00(void) {
    return (D_80159990[0].unk80 & 0x2400000) == 0x400000;
}
s32 func_80FFFF04(void) {
    D_80159990[0].unk80 = 0;
    return (D_80159990[0].unk86 & 0xA) == 2;
}
""", "expect": [("f", "man +0x80: 4 bytes wide here, 2 at +0x80 and +0x82")], "clean": ("func_80FFFF04",)},
    {"title": "a loop over the bytes of wider numbers, half of a local, and a struct copied as another type",
     "file": CONTROL, "add": """#include "common.h"
typedef struct { s32 a; s32 b; } Words;
typedef struct { s16 a[4]; } Halves;
extern u8 D_801590E0[];
s32 func_80FFFF00(void) {
    s32 numbers[2];
    s32 sum = 0;
    s32 i;
    numbers[0] = D_801590E0[0];
    numbers[1] = D_801590E0[1];
    for (i = 0; i < 8; i++) {
        sum += ((u8 *)numbers)[i];
    }
    return sum;
}
s16 func_80FFFF04(s32 number) {
    return *(s16 *)&number;
}
s16 func_80FFFF08(void) {
    Words from;
    Halves to;
    from.a = D_801590E0[2];
    from.b = D_801590E0[3];
    to = *(Halves *)&from;
    return to.a[1];
}
s32 func_80FFFF0C(void) {
    Words from;
    Words to;
    from.a = D_801590E0[2];
    from.b = D_801590E0[3];
    to = from;
    return to.b;
}
""", "expect": [("f", "numbers in func_80FFFF00"), ("f", "number in func_80FFFF04"), ("f", "to in func_80FFFF08")],
     "clean": ("func_80FFFF0C",)},
    {"title": "a list of 16-bit numbers that only a table of addresses names is read by its bytes", "file": CONTROL,
     "add": """#include "common.h"
extern u8 *D_8004918C[];
u8 func_80FFFF00(s32 i) {
    return D_8004918C[i][3];
}
s32 func_80FFFF04(s32 i) {
    return ((u16 *)D_8004918C[i])[1] & 0xFF;
}
""", "expect": [("f", "1 byte wide here, 2 at +0x2")], "clean": ("func_80FFFF04",)},
    {"title": "a palette that stays big-endian is read as the PC's numbers", "file": CONTROL,
     "add": """#include "common.h"
s32 func_80FFFF00(void) {
#ifdef TARGET_PC
    return *(u16 *)D_80154A08[0].pal;
#else
    return 0;
#endif
}
s32 func_80FFFF04(void) {
#ifdef TARGET_PC
    return READ_BE16(D_80154A08[0].pal);
#else
    return 0;
#endif
}
""", "expect": [("f", "2 big-endian at +0x0")], "clean": ("func_80FFFF04",)},
    {"title": "a struct with bit-fields", "file": CONTROL, "add": """#include "common.h"
typedef struct { u8 high : 4; u8 low : 4; } Nibbles;
extern Nibbles D_801590E0[];
s32 func_80FFFF00(void) {
    return D_801590E0[0].high;
}
""", "expect": [("f", "Nibbles: has bit-fields")]},
]


def elements_by_pairs(units: dict, runs: dict) -> dict:
    """Widths._elements as it was before it searched ranges: every pair of runs, then every place for every run. It
    is kept only for path_controls, which checks that the faster search gives the same units."""
    units, more = {k: list(v) for k, v in units.items()}, defaultdict(list)
    starts = [(o, w) for o, w, _ in units]
    for a in runs:
        starts += [(max(a[0], b[0]), 1) for b in runs if b[3:] != a[3:] or (b[0] - a[0]) % a[2] or b[2] != a[2]]
    for (first, end, step, width, order), uses in runs.items():
        found = {first}
        for o, w in starts:
            n = max((o - first - width) // step + 1, 0)
            while (at := first + n * step) < min(o + w, end):
                found.add(at)
                n += 1
        for at in found:
            more[(at, width, order)] += uses
    for k, uses in more.items():
        units[k] = units.get(k, []) + uses
    return units


def path_controls(root: Path) -> int:
    """Controls of the paths that the set "boot" needs, which the planted mistakes of CONTROLS (the set "match") do not
    reach. They need no clang, only build.json and the ROM's data. Each prints ok or FAILED; the result is the number
    of failures."""
    bad = 0

    def say(ok: bool, title: str, detail: str) -> None:
        nonlocal bad
        bad += not ok
        print(f"{'ok' if ok else 'FAILED'}: {title}: {detail}", flush=True)

    choices = port_calls.port_choices(root)
    if "boot" in choices["SET_OVERLAYS"] and {1, 3, 4} <= set(choices["SET_OVERLAYS"]["boot"]):
        # 1. RECORDS' arrays in overlay 4's memory count only where overlay 4 is loaded
        with_3, with_4 = (port_calls.Decomp(root, "boot", False, c) for c in ((1, 3), (4,)))
        low, high = with_3.span[3]
        inside = sorted(sym for r in RECORDS.values() for sym in r["arrays"] if low <= int(sym[2:], 16) < high)
        m3, m4 = Memory(with_3, set()), Memory(with_4, set())
        wrong = [sym for sym in inside if m3.record_at(int(sym[2:], 16))]
        lost = [sym for sym in inside if not m4.record_at(int(sym[2:], 16))]
        say(bool(inside) and not wrong and not lost, "an array of RECORDS in overlay 4's memory, read while overlay 3 "
            "is loaded", f"{plural(len(inside), 'array')} of RECORDS lie in overlay 3's memory; taken as records with "
            f"overlays 1 and 3: {', '.join(wrong) or 'none'}; not taken with overlay 4: {', '.join(lost) or 'none'}")
        # 2. RECORDS' overlay arrays count only where their overlay is loaded: overlay 2's, collision names included,
        # are their records with overlays 1 and 2, and not with overlay 4, which has other data at their addresses (a
        # record of overlay 4's own, such as a "linked" one at 0x8014B730, is right there)
        with_2 = port_calls.Decomp(root, "boot", False, (1, 2))
        m2 = Memory(with_2, set())
        of_2 = sorted((sym, name) for name, r in RECORDS.items() for sym in r.get("overlay arrays", {}).get(2, {}))

        def taken_as(memory: Memory, sym: str, name: str) -> bool:
            hit = memory.record_at(address_of(sym))
            return hit is not None and hit[0] == name

        lost_2 = [sym for sym, name in of_2 if not taken_as(m2, sym, name)]
        wrong_2 = [sym for sym, name in of_2 if taken_as(m4, sym, name)]
        named = m2.name("D_80150640_ovl2", True)[0][0] == "R"
        say(bool(of_2) and not lost_2 and not wrong_2 and named, "an overlay array of RECORDS, read with and without "
            "its overlay", f"{plural(len(of_2), 'array')} of overlay 2; not taken with overlays 1 and 2: "
            f"{', '.join(lost_2) or 'none'}; taken with overlay 4: {', '.join(wrong_2) or 'none'}; the collision name "
            f"D_80150640_ovl2 {'is' if named else 'is not'} a record")
        # 3. a word of a switch's jump table is no address of data (the build.json names of data stand for the names
        # that C files use, so that the words that hold addresses of data give places)
        program = Program([], Memory(with_3, {n for n in with_3.symbols if _SYMBOL.match(n)}), with_3, False)
        code = with_3.code[3]
        tables = [a for a, w in m3.words.items() if code[0] <= w < code[1] and not with_3.functions_at(w, "overlay 3")]
        def address(o: tuple, at: int) -> int | None:      # where a place of a variable lies, if it has an address
            m = _SYMBOL.match(o[1]) if o[0] == "g" else None
            if m or o[0] == "g" and o[1].startswith("the data at 0x"):
                return int(m.group(1) if m else o[1].split()[-1], 16) + at
            return None
        into = sorted({o[1] for points in program.points for o, at in points
                       if code[0] <= (address(o, at) or 0) < code[1]})
        # (the control is not empty: the other words that hold addresses of data still give places)
        kept = sum(1 for points in program.points for o, _ in points if o[0] == "g")
        say(bool(tables) and not into and kept > 0, "the words of overlay 3's jump tables",
            f"{plural(len(tables), 'word')} of overlay 3's data point inside its code where no function starts; "
            f"objects in the code that the solver makes of them: {', '.join(into[:5]) or 'none'}; "
            f"{plural(kept, 'place')} of data kept from the other words")
    else:
        print("note: no set \"boot\" with overlays 1, 3 and 4 in tools/port_filelist.py: its two controls are left out")
    # 4. the elements of runs: the range search gives what the pairwise search gave
    import random
    rng, differ, cases = random.Random(16), 0, 300
    stub = SimpleNamespace(memory=SimpleNamespace(words={}), record=lambda obj: None, n64_size={}, pc_symbols=[])
    for case in range(cases):
        w = Widths(stub)
        obj = ("g", f"D_case{case}")
        for _ in range(rng.randint(0, 6)):
            w.units[obj][(rng.randint(-8, 120), rng.choice((1, 2, 4)), rng.choice(("", "big-endian")))].append(
                ("src/a.c", rng.randint(1, 9), "r", "x", None))
        for _ in range(rng.randint(1, 12)):
            step, first = rng.choice((1, 2, 4, 6, 8, 12)), rng.randint(-4, 100)
            width = rng.choice([x for x in (1, 2, 4) if x <= step])
            key = (first, first + rng.randint(1, 60), step, width, rng.choice(("", "", "big-endian")))
            w.runs[obj][key] = [("src/b.c", rng.randint(1, 9), "w", "y", None) for _ in range(rng.randint(1, 3))]
        want = elements_by_pairs(w.units[obj], w.runs[obj])
        w._elements()
        got = w.units[obj]
        differ += {k: list(dict.fromkeys(v)) for k, v in want.items() if v} != {k: v for k, v in got.items() if v}
    say(differ == 0, "the elements of small arrays, found by ranges", f"{cases} generated objects, "
        f"{differ} of them with other units than the pairwise search gives")
    # 5. copies that would give an object runs without end stop at MOST_RUNS, and the object is named
    w = Widths(stub)
    w.rows = {}
    obj = ("g", "D_80FFFF00")
    w.runs[obj][(0, 8, 4, 4, "")] = [("src/c.c", 3, "r", "z", None)]
    w.copies = [((obj, 0), (obj, 2), 0, "src/c.c", 5)]      # copied onto itself, 2 bytes on: every copy moves the runs
    w._copied()
    say(len(w.runs[obj]) == Widths.MOST_RUNS and bool(w.cut.get(obj)), "copies that give one object runs without end",
        f"{Checker.show(obj)} kept {len(w.runs[obj])} runs (the most is {Widths.MOST_RUNS}), "
        f"{len(w.cut.get(obj, ()))} more not followed")
    return bad


def self_test(a) -> int:
    root = a.decomp.resolve()
    _, clang = prepare(a, root)
    start, bad = time.monotonic(), path_controls(root)
    with tempfile.TemporaryDirectory(prefix="port_layouts_") as folder:
        copy = Path(folder) / "decomp"
        copy.mkdir()
        for name in ("include", "tools", "src", "docs", "port"):
            if (root / name).is_dir():
                shutil.copytree(root / name, copy / name, ignore=shutil.ignore_patterns("__pycache__"))
        shutil.copy2(root / "build.json", copy / "build.json")
        for name in ("asm", "assets"):                # the ROM's data, only read
            os.symlink((root / name).resolve(), copy / name)
        file_set = port_calls.read_file_set(root, a.files_from, a.set)
        results = {}
        for title, tree in (("the decompilation", root), ("an unchanged copy", copy)):
            facts = read_files(clang, tree, file_set, a.jobs)
            unreadable(facts)
            decomp = port_calls.Decomp(tree, a.set)
            types = header_types(clang, tree, RECORDS)
            results[title] = findings(Checker(facts, decomp, types))
        same = results["the decompilation"] == results["an unchanged copy"]
        bad += not same
        print(f"{'ok' if same else 'FAILED'}: an unchanged copy gives the same "
              f"{len(results['an unchanged copy'])} findings", flush=True)
        before = {(r["file"], r["class"], r["what"], r["detail"]) for r in results["an unchanged copy"]}
        for control in CONTROLS:
            path = copy / control["file"]
            old = path.read_bytes() if path.exists() else None
            if "replace" in control:
                text = old.decode("utf-8") if old else ""
                if text.count(control["replace"][0]) != 1:
                    print(f"FAILED: {control['title']}: {control['file']} no longer holds the text that this control "
                          "changes; correct CONTROLS")
                    bad += 1
                    continue
                path.write_text(text.replace(*control["replace"]), encoding="utf-8")
            else:
                path.write_text(control["add"], encoding="utf-8")
            changed = read_files(clang, copy, [control["file"]], 1)
            unreadable(changed)
            check = Checker([f for f in facts if f["file"] != control["file"]] + changed, decomp, types)
            fresh = [r for r in findings(check) if (r["file"], r["class"], r["what"], r["detail"]) not in before]
            own = [r for r in fresh if r["file"] == control["file"] or control["file"] in r["file"]
                   or "replace" in control]
            lost = [e for e in control["expect"]
                    if not any(r["class"] == e[0] and e[1] in f"{r['what']}: {r['detail']}" for r in own)]
            wrong = []
            if "clean" in control:
                text = control["add"].split("\n")
                for name in control["clean"]:
                    first = next(i for i, t in enumerate(text, 1) if re.search(rf"\b{name}\(", t))
                    last = next(i for i, t in enumerate(text, 1) if i > first and t == "}")
                    wrong += [f"{name}: {r['class']} {r['what']}: {r['detail']}" for r in own
                              for n in re.findall(r"\d+", r["lines"]) if first <= int(n) <= last]
            bad += bool(lost or wrong)
            print(f"{'FAILED' if lost or wrong else 'ok'}: {control['title']}: "
                  + ("; ".join([f"not found: {c} {t}" for c, t in lost] + [f"found in right code: {w}" for w in wrong])
                     or ", ".join(f"{c} ({t})" for c, t in control["expect"]) + " found"), flush=True)
            if old is None:
                path.unlink()
            else:
                path.write_bytes(old)
        # --llp64: a long of the game's own is found, a long long, a long double and a string are not.
        path = copy / "src" / "main" / "func_80FFFF00.c"
        path.write_text('#include "common.h"\nconst char *D_80FFFF10 = "too long";\nlong long D_80FFFF18;\n'
                        'long double D_80FFFF20;\nunsigned long D_80FFFF28;\n', encoding="utf-8")
        found = [line for _, line, _ in windows_longs((clang, str(copy), "src/main/func_80FFFF00.c"))]
        path.unlink()
        bad += found != [5]
        print(f"{'ok' if found == [5] else 'FAILED'}: --llp64: of a string, a long long, a long double and an "
              f"unsigned long, only the unsigned long is found (lines found: {found})", flush=True)
    print(f"port_layouts self-test: {len(CONTROLS) + 1} controls, 5 controls of the set \"boot\"'s paths and an "
          f"unchanged copy, {plural(bad, 'failure')} "
          f"({time.monotonic() - start:.0f} s)")
    return 1 if bad else 0


if __name__ == "__main__":
    if os.environ.get("PYTHONHASHSEED") != "0":    # the order of a set decides which addresses MOST_OFFSETS cuts off:
        os.environ["PYTHONHASHSEED"] = "0"         # with Python's random order two runs could differ in a detail
        os.execv(sys.executable, [sys.executable, *sys.argv])
    sys.exit(main())
