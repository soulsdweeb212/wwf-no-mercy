"""Finds the calls in the PC port's game files that would behave differently on a 64-bit PC than on the N64.
Adapted from tools/port_calls.py of the WCW/nWo Revenge decompilation (its port-groundwork branch, written for
Turnbuckle Dive).

What it is for
--------------
Final Mutiny, the PC port, compiles the game's own C files: for its developer program, the set that
tools/port_filelist.py --set match lists (files of the main program and of overlay 4, the match). A call works only if
the caller and the called function agree on where each argument travels.
- On the N64 (KMC GCC 2.7.2 with -mips3 -mgp32 -mfp32: the O32 calling convention) pointers, integers and floats are
  all 32 bits. The first four argument words travel in the registers $a0 to $a3, except that the first two arguments
  travel in $f12 and $f14 when they are floats and only floats come before them. A result comes back in $v0.
- So a call can go through a declaration that differs from the function's definition (an s32 where the function takes
  a pointer, or an s32 holding a float's bits where it takes an f32) and still do what the original did. The
  decompilation keeps such declarations, because the N64 code it must match depends on them.
- On a 64-bit PC (x86-64 with the System V convention, as on Linux) pointers are 64 bits, integers and pointers travel
  in rdi, rsi, rdx, rcx, r8 and r9, and floats in xmm0 to xmm7. The same call can then cut a pointer to 32 bits, or
  hand the function a different number.
- On 64-bit Windows (the Microsoft x64 convention) a caller sets only the bits of the type its declaration gives an
  argument, where the System V compilers widen an 8- or 16-bit integer to 32 bits. So an integer narrower than its
  parameter (an s8 -1 where the function reads an s16) arrives with the rest of the register unset: 255, or anything
  (class F3). And there only the first four arguments travel in registers (rcx, rdx, r8 and r9, or xmm0 to xmm3); from
  the fifth on, each one has 8 bytes of the stack, of which the caller writes only its own type's: a literal 0 passed
  as an s32 where the function reads a pointer leaves the pointer's upper half as it was (class A3). And an argument
  goes by its number in the list, where System V counts integers and floats apart, so a call whose floats and integers
  System V brings to the right registers can still bring the function another argument there (class O). The tool
  rates those three alone for Windows; the rest it rates for System V.
This tool finds every call in the set whose caller sees the called function differently from its definition, in a way
that changes what happens on such a PC, and rates the effect. It also finds every name of a function that a file
declares as a variable (class N): that is not a call, but on the PC such a file would read the bytes of compiled code.

How it works
------------
1. It takes the file set from tools/port_filelist.py --set match, or from the list given with --files-from. The set's
   name (--set, "match" unless given) also tells which overlays the program has beside the main program: SET_OVERLAYS
   at the top of tools/port_filelist.py (overlay 4 for the match). Where each overlay lies is read from build.json's
   segments.
2. It has clang read every C file of the main program and of the set's overlays the way the port compiles them
   (PC_FLAGS below), and reads each file's syntax tree (clang's JSON AST): the function definitions, with the type of
   each parameter and how the function uses it; every call, with the types the caller sees; the extern variables and
   the lines that use them.
3. For each call made in the set it finds the definition the call reaches, as the calling file sees memory: a static
   function of the caller's own file first, then the function of that name in the main program or in an overlay the
   file can see, then a function's other name: an __attribute__((alias)), or a name that build.json's "symbols" puts
   at the address where a function starts (the N64 link resolves those through build/game.ld). The five overlays
   share their addresses, so one address can be the start of a function in several of them. A file of the main
   program sees the overlays the set's program has; a file of an overlay sees its own overlay first. So the main
   program's call of func_800EE640 is rated against overlay 4's func_800EE640, not overlay 1's func_800EE640_ovl1.
   Overlay 4's names spell out their address, so in a program without overlay 4 such a name stands for the function
   an overlay the file can see has there (func_800D9960 is overlay 1's func_800D9960_ovl1 when the program has
   overlay 1); a name with an overlay's mark (_ovl1) names that overlay's function alone. A call that only an overlay
   outside the program can satisfy stops the tool (exit status 2): the set is incomplete, or the file is wrong.
   A call through a table of function addresses (D_80144CF0[i](task)) reaches every function the table holds, and each
   is rated against the type the call uses. A table is a name in data that the ROM fills, whose 32-bit words, from the
   name's address up to the next label, include addresses where functions start, as the file that reads the data sees
   memory. The data is the main program's (the .word lines of asm/data, whose labels are asm/data's own) and that of
   each overlay of the set (assets/ovl4_data.bin, whose labels are the build.json symbols inside it, without those
   that belong to another overlay: a name used only by C files of overlays that are never in memory with this one,
   a name no C file uses that lies where a function of such an overlay starts, or a name func_... that lies where
   such a function starts, whoever uses it; this tool looks for the names in the text of the C files, comments left
   out). tools/port_filelist.py cuts the data at the same labels, and so finds
   the same functions in each table. The words of the overlay table (OVERLAY_TABLE_LABELS in tools/port_filelist.py)
   are load addresses and are not followed.
   All that data comes from the ROM: build.py's first run extracts it. port/call_tables_SET.txt (SET the set's name)
   can keep the functions each table holds, for a machine with no ROM (CI, releases). Where the data is there, the
   tool reads the tables from it; when the list is there too it must say the same, and when it is missing the summary
   says so. Where the data is not there, the tool reads the list, and stops when a name in it is no longer in
   build.json. --tables prints the list.
4. For each argument it works out, on both machines, which register or stack slot the caller writes and which one the
   definition reads, and it compares the integer widths and the result. Each difference becomes a finding with a class
   and an effect (CLASSES and EFFECTS below). A call's effect is that of its worst finding. A difference in a parameter
   that the function never reads before writing it changes nothing (class Z): the tool follows each definition's paths
   (WrittenFirst), also the paths that a constant argument picks in a switch on another parameter. A struct passed
   or returned by value is compared by its layout on the PC (sizes, offsets, integer, float or pointer), not by its
   type's name: each game file defines its own structs.
5. It also flags an integer that the caller's PC declaration turns into a float by value where the N64 passed the
   integer itself. On the PC a game file's own declaration often stands behind #ifndef TARGET_PC, so the caller sees
   include/port_decls.h's float parameter, and C converts the integer's value: an s32 that holds 100.0f's bits
   (0x42C80000) arrives as 1120403456.0f. To know what the N64 passed, clang reads each reported file a second time as
   the N64 compiler does (N64_FLAGS below: TARGET_PC undefined), and each call is paired with the same call there (a
   function that include/port.h renames for the PC, such as bzero, is paired under its N64 name). The argument is
   flagged when that view does not convert it to a float too: the declaration KMC GCC reads has an integer there, or
   no prototype. A conversion the N64 makes as well (its declaration has a float there) is the original game's own,
   and is not flagged; nor is a literal 0, which is 0.0f either way. A call written only for the PC (in an #ifdef
   TARGET_PC block, with no N64 call to pair it with) is flagged when the integer is a float's storage read through an
   integer pointer (*(s32 *)&f), or an extern variable that another file declares as a float, or an integer constant
   of 2^24 or more (a float's bits, like 0x3F800000 for 1.0f). Other forms in such a call, such as an s32 local or an
   integer-typed table that holds a float's bits, are not seen; a call written only for the PC should pass the f32
   itself.
   The reverse is flagged too: a float that the caller's PC declaration turns into an integer by value where the N64
   passed the float itself. The N64 code declares such a parameter f32 and the function takes an s32, so it receives
   the float's bits; with an s32 declaration the PC would pass 1 for 1.5f, and no compiler says so. A literal 0.0f is
   not flagged (its bits are 0), nor is a call written only for the PC, which has no N64 call to compare with.
6. A call to a function outside the set must reach code that the port replaces (the choices at the top of
   tools/port_filelist.py, read from its text): Nintendo SDK code listed in docs/sdk_functions.md, which the port
   replaces with a stand-in, or one of the game files it replaces with its own version. Any other function outside the
   set means that the set is incomplete, and the tool stops. Such a call is rated SDK or replaced, apart from a finding
   on the caller's side of an SDK call (see EFFECTS), which counts as for any other call. A call of a name that is no
   function of the program also stops the tool, unless include/port.h or include/port_decls.h declares the name (the
   port supplies it) or it is one of the compiler's __builtin_ functions.
7. For each extern variable a file of the set declares (in the file, or in a header when the file uses it), it looks
   the name up as it does a call's. When the name is a function of the program (func_800F4BAC, which
   src/main/func_8000AAF4.c declares "extern u8 func_800F4BAC[]" and reads a table through), the declaration becomes
   a row of class N, beside the call rows, at the declaration's line: a wrong value when the file uses the name,
   harmless when it only declares it. It is not a call, but on the PC such a file reads the bytes of compiled code.
   (On the N64 that address holds whatever is loaded there: for func_800F4BAC, overlay 1's data while overlay 1 is
   in memory.)
8. It prints every row rated crash or wrong value that the --allow file does not list, then a summary: the rows by
   class and effect, the calls through each table of function addresses, the main program's calls into an overlay
   by name, the class N rows, and the calls written only for the PC. --tsv writes every flagged call and class N row,
   and --externs the extern variables that the set's files declare with more than one type (a pointer in one file
   and an integer in another, or different widths).

Usage, from source/ (Python 3.8 or later with only its standard library, and clang; checked with clang 18):
    python3 tools/port_calls.py --jobs 2                    every call rated crash or wrong value, and the summary
                                                            (--jobs: clang processes at a time, by default as many
                                                            as the CPU has threads; a full run takes about 40 s with
                                                            two on a quiet machine)
    python3 tools/port_calls.py --jobs 2 --tsv /tmp/calls.tsv --externs /tmp/externs.tsv
    python3 tools/port_calls.py --allow FILE                FILE lists the rows that wait for a later step (each
                                                            line: FILE:LINE, the callee, the class and a reason,
                                                            separated by tabs)
    python3 tools/port_calls.py --files-from LIST           the file set from LIST (one path per line)
    python3 tools/port_calls.py --set NAME                  another program of tools/port_filelist.py's SETS (its
                                                            files, and its overlays from SET_OVERLAYS)
    python3 tools/port_calls.py --only src/main/func_8000BAD8.c    report only the calls made in these files
                                                            (all after one --only; a second --only replaces the first)
    python3 tools/port_calls.py --self-test                 the controls of the lookup of names in a program with
                                                            several overlays (the set "boot"; needs no clang)
    python3 tools/port_calls.py --tables                    the tables of function addresses and the functions each
                                                            holds, as port/call_tables_SET.txt keeps them for a machine
                                                            with no ROM (needs the ROM's data, not clang; it checks
                                                            no calls)
It writes nothing but the --tsv and --externs files, which must lie outside the decompilation or in a folder of it
that git ignores (notes/).

Exit status: 0 when no row is rated crash or wrong value, apart from those the --allow file lists; 1 when one is (for a
set other than "match" whose list tools/port_filelist.py gives with errors, also when a call cannot be followed: that is
a finding of the measurement; --self-test: when a control fails); 2
when it cannot run (no clang, no file set, an incomplete file set, a call that only an overlay outside the program can
satisfy, a call of a name that is no function, a file clang gives no syntax tree for, a malformed allow file, a fault
in this tool, a reported file whose N64 view clang gives no syntax tree for, port/call_tables_SET.txt out of date, or
missing where the ROM's data is missing too, PC_FLAGS that differ from those of tools/port_check.py, a --tsv or
--externs file inside the decompilation where git does not ignore it).
"""
from __future__ import annotations

import argparse
import ast
import bisect
import itertools
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import traceback
from collections import Counter, defaultdict
from concurrent.futures import ProcessPoolExecutor
from pathlib import Path

# ---- The port's flags for game files ------------------------------------------------------------------------------
# PC_FLAGS mirror fm_game_code() in Final Mutiny's CMakeLists.txt, in the order CMake writes them into
# compile_commands.json: its compile definitions, its include directory (clang runs in the decompilation's folder), -g
# from the Debug build type, -std=gnu17 from C_STANDARD 17 with C_EXTENSIONS ON, then its compile options. The port's
# settings are copied into three tools: here, as PC_FLAGS in tools/port_check.py, and as PC_DEFINES in
# tools/port_filelist.py. When fm_game_code() changes, change all three. This tool stops when its flags differ from
# those of tools/port_check.py (same_flags below).
PC_FLAGS = [
    "-DAVOID_UB", "-DF3DEX_GBI_2", "-DNON_MATCHING", "-DTARGET_PC",
    "-Iinclude",
    "-g",
    "-std=gnu17",
    "-fno-strict-aliasing", "-fwrapv", "-fsigned-char", "-ffp-contract=off",
    "-ftrivial-auto-var-init=zero",
    "-Werror=implicit-function-declaration", "-Werror=int-conversion", "-Werror=pointer-to-int-cast",
    "-Werror=int-to-pointer-cast",
]
# ---- end of the port's flags --------------------------------------------------------------------------------------


# The PC the calls are checked for: 64-bit x86 with the System V calling convention.
CLANG_TARGET = "--target=x86_64-linux-gnu"
# The N64 view: the text KMC GCC reads (build.json's compiler command defines nothing, so TARGET_PC is undefined and
# every game file's own declarations count), read by clang for 32-bit big-endian MIPS, as C89 with GCC's extensions
# (GCC 2.7.2's dialect, in which a call to an undeclared function declares it). The game's matched code mixes pointers
# and integers freely, which clang 18 would refuse; these flags make it accept that, as GCC 2.7.2 does. Only the
# conversions clang applies to each call's arguments are read from this view (step 5 at the top of this file).
N64_TARGET = "--target=mips-linux-gnu"
N64_FLAGS = ["-Iinclude", "-std=gnu89", "-w", "-Wno-int-conversion", "-Wno-incompatible-function-pointer-types",
             "-Wno-implicit-function-declaration", "-Wno-implicit-int"]
# Check the code and dump its syntax tree as JSON, without stopping after a number of errors.
DUMP_FLAGS = ["-fsyntax-only", "-ferror-limit=0", "-fno-color-diagnostics", "-Xclang", "-ast-dump=json"]

# Effects. A call's effect is the worst of its findings', unless the called function lies outside the set (SDK,
# replaced) or clang could not build the call (not rated). Crash and wrong value block: exit status 1.
# - crash: a pointer is cut to 32 bits, or the function reads a pointer from a place that holds something else.
# - wrong value: the function gets, or the caller gets back, a different number than on the N64.
# A3 and F3 are rated for 64-bit Windows only.
# - clang-only: an integer argument wider than its parameter. GCC at any optimisation and clang at -O0 narrow it in the
#   called function, as the N64 code does; clang at -O1 and above counts on the caller to have narrowed it.
# - harmless: the two sides differ, but the PC does what the N64 does.
# - SDK: the called function is Nintendo SDK code that the port replaces with a stand-in, whose types decide. The
#   decompilation's C of an SDK function often declares a pointer parameter as s32, as the N64 code it matches allows,
#   where the stand-in takes the pointer; so a finding about the function's own types does not count. A finding on the
#   caller's side does (caller_side below): the caller passes an integer where the function reads a pointer, reads a
#   pointer result as an integer, or leaves out an argument. Such a call is rated crash or wrong value like any other.
# - replaced: the called function is game code that the port replaces with its own version, which decides.
# - not rated: clang reported an error inside the call (the compile check covers it).
# A row of class N is not a call: a file declares a function's name as a variable. It is a wrong value when the file
# uses the name, harmless when it only declares it.
CRASH, WRONG, CLANG_ONLY, HARMLESS = "crash", "wrong value", "clang-only", "harmless"
SDK, REPLACED, NOT_RATED = "SDK", "replaced", "not rated"
EFFECTS = (CRASH, WRONG, CLANG_ONLY, HARMLESS, SDK, REPLACED, NOT_RATED)
SEVERITY = {CRASH: 4, WRONG: 3, CLANG_ONLY: 2, HARMLESS: 1, NOT_RATED: 0}
BLOCKING = (CRASH, WRONG)

# Classes of findings; docs/port.md's section on this tool explains each letter.
CLASSES = {
    "A1": "pointer into an integer parameter",
    "A2": "integer where a pointer is read",
    "A3": "literal 0 for a pointer on the stack (64-bit Windows)",
    "B": "pointer and integer results mixed up",
    "C1": "float and integer mixed up",
    "C2": "64-bit argument after the N64's pad",
    "D": "argument missing",
    "E": "result of a void function used",
    "F1": "integer wider than the parameter",
    "F2": "narrow result read at full width",
    "F3": "integer narrower than the parameter (64-bit Windows)",
    "G": "function pointer made from integers",
    "H": "struct passed or returned by value",
    "N": "function's name declared as a variable",
    "O": "other difference",
    "Z": "difference without effect",
    "X": "compile error in the call",
}


def caller_side(finding: tuple, d: dict) -> bool:
    """Whether a finding is the caller's own fault, whatever types the called function has: an integer passed where
    the function reads a pointer (A2, A3), a missing argument (D), or a pointer result read as an integer (B)."""
    return finding[0] in ("A2", "A3", "D") or (finding[0] == "B" and d["ret_class"][0] == "p")


def plural(n: int, word: str) -> str:
    """'1 file', '2 files'."""
    return f"{n} {word}{'s' * (n != 1)}"


class Failure(Exception):
    """A reason the tool cannot run (exit status 2)."""


# ---------------------------------------------------------------------------------------------------------------------
# C types as clang prints them, sorted into the few kinds that decide how a value travels.
# ---------------------------------------------------------------------------------------------------------------------
_QUALIFIERS = re.compile(r"\b(?:const|volatile|restrict|__restrict|_Atomic)\b")
_ANONYMOUS = re.compile(r"\((?:unnamed|anonymous) [^)]*\)")   # "struct (unnamed struct at include/x.h:3:9)"
_ATTRIBUTE = re.compile(r"\s*__attribute__\(\(.*\)\)\s*$")
_INTEGERS = {"char": (1, "s"), "signed char": (1, "s"), "unsigned char": (1, "u"), "_Bool": (1, "u"),
             "short": (2, "s"), "unsigned short": (2, "u"), "int": (4, "s"), "unsigned int": (4, "u")}
KIND_WORDS = {"p": "a pointer", "f": "a float", "d": "a double", "i": "an integer of 4 bytes or less",
              "q": "a 64-bit integer", "L": "a long", "s": "a struct", "v": "void", "?": "a value of unknown type"}


def _clean(t: str) -> str:
    return re.sub(r"\s+", " ", _QUALIFIERS.sub("", t)).strip()


def type_class(t: str | None, typedefs: dict) -> tuple:
    """(kind, bytes, sign) of a type. The kinds are the keys of KIND_WORDS: p pointer (arrays and functions are passed
    as pointers), f float, d double, i integer of 4 bytes or less, q long long (8 bytes on both machines), L long (4
    bytes on the N64, 8 on the PC), s struct or union passed by value, v void, ? anything else."""
    if not t:
        return ("?", 0, "")
    t = _clean(t)
    for _ in range(10):                               # follow typedefs: s32 -> int
        if t not in typedefs or typedefs[t] == t:
            break
        t = _clean(typedefs[t])
    bare = _ANONYMOUS.sub("", t)
    if "*" in bare or "[" in bare or "(" in bare:
        return ("p", 8, "u")
    if bare in ("float", "double", "long double", "void"):
        return {"float": ("f", 4, ""), "void": ("v", 0, "")}.get(bare, ("d", 8, ""))
    if re.match(r"(?:struct|union)\b", bare):
        return ("s", 0, "")
    if bare.startswith("enum "):
        return ("i", 4, "u")
    if bare in ("long long", "unsigned long long", "long", "unsigned long"):
        return ("q" if "long long" in bare else "L", 8, "u" if bare.startswith("unsigned") else "s")
    if bare in _INTEGERS:
        return ("i",) + _INTEGERS[bare]
    return ("?", 0, bare)


def split_function_type(t: str) -> tuple:
    """'RET (PARAMS)', or a pointer to one ('RET (*)(PARAMS)'), as (RET, PARAMS); PARAMS is None for other types."""
    t = _ATTRIBUTE.sub("", t.strip())
    if not t.endswith(")"):
        return t, None
    depth = 0
    for i in range(len(t) - 1, -1, -1):
        depth += {")": 1, "(": -1}.get(t[i], 0)
        if depth == 0:
            ret = t[:i].strip()
            return (ret[:-3].strip() if ret.endswith("(*)") else ret), t[i + 1:-1]
    return t, None


def split_parameters(text: str | None) -> list | None:
    """A function type's parameter types: None when it has no prototype ("()"), [] for "(void)"."""
    if text is None or not text.strip():
        return None
    if text.strip() == "void":
        return []
    out, depth, cur = [], 0, ""
    for ch in text:
        depth += {"(": 1, "[": 1, ")": -1, "]": -1}.get(ch, 0)
        if ch == "," and depth == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    return out + [cur.strip()]


def declaration(t: str, name: str) -> str:
    """'Vec3 *' and 'v' as 'Vec3 *v'; 's32' and 'x' as 's32 x'."""
    return f"{t}{name}" if t.endswith("*") else f"{t} {name}".strip()


# ---------------------------------------------------------------------------------------------------------------------
# Reading one file's syntax tree. This part runs in worker processes, one file at a time.
# ---------------------------------------------------------------------------------------------------------------------
def _discards(parent: str, index: int, count: int) -> bool:
    """True when the child at index of a node of kind parent is a statement, whose value nobody uses."""
    if parent in ("CompoundStmt", "DefaultStmt", "LabelStmt"):
        return True
    if parent == "CaseStmt":
        return index == count - 1
    if parent in ("IfStmt", "WhileStmt", "SwitchStmt"):
        return index > 0
    if parent == "DoStmt":
        return index == 0
    if parent == "ForStmt":                     # children: init, condition variable, condition, increment, body
        return index in (0, 3, 4)
    return False


def _qual(node: dict) -> str:
    return (node.get("type") or {}).get("qualType", "")


def _desugared(node: dict) -> str:
    t = node.get("type") or {}
    return t.get("desugaredQualType") or t.get("qualType", "")


def _typedef_target(node: dict) -> str:
    """What a typedef stands for. For `typedef enum { ... } Name;` (an enum with no tag of its own) clang gives the
    name itself as the plain type and "enum Name" as the written one: the written one says it is an integer."""
    t = node.get("type") or {}
    written = t.get("qualType", "")
    return written if written.startswith("enum ") and _desugared(node) == node.get("name") else _desugared(node)


def _children(node: dict) -> list:
    return [c for c in node.get("inner", ()) if isinstance(c, dict)]


def _under(node: dict, kinds: tuple) -> dict:
    """The expression under any number of nodes of the given kinds (implicit casts, parentheses)."""
    while node.get("kind") in kinds and node.get("inner"):
        node = node["inner"][0]
    return node


def _constant(node: dict):
    """('zero' | 'int' | 'float', value) for a literal under casts, parentheses and a unary minus; else None."""
    negative = False
    while node.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr", "ParenExpr", "UnaryOperator") \
            and node.get("inner"):
        if node["kind"] == "UnaryOperator":
            if node.get("opcode") not in ("-", "+"):
                return None
            negative ^= node.get("opcode") == "-"
        node = node["inner"][0]
    if node.get("kind") in ("IntegerLiteral", "CharacterLiteral"):
        v = -int(node["value"]) if negative else int(node["value"])
        return ("zero" if v == 0 else "int", v)
    if node.get("kind") == "FloatingLiteral":
        return ("float", -float(node["value"]) if negative else float(node["value"]))
    return None


def _cast_pointers(node: dict) -> list:
    """For an expression that reads memory through a pointer (*p, p[i]), the types the pointer had before the C casts
    the caller wrote on it, as clang prints them: ['f32 *'] for *(s32 *)&f. facts() then tells whether one of them
    points to floats: the value read is then a float's bits."""
    node = _under(node, ("ParenExpr",))
    if not ((node.get("kind") == "UnaryOperator" and node.get("opcode") == "*")
            or node.get("kind") == "ArraySubscriptExpr") or not node.get("inner"):
        return []
    pointer, cast_seen, out = node["inner"][0], False, []
    while pointer.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr", "ParenExpr") and pointer.get("inner"):
        cast_seen = cast_seen or pointer.get("kind") == "CStyleCastExpr"
        pointer = pointer["inner"][0]
        if cast_seen:
            out.append(_desugared(pointer))
    return out


def _variable(node: dict) -> str | None:
    """The variable an expression reads, directly or as an element of it (x, x[i]); else None."""
    node = _under(node, ("ParenExpr", "ImplicitCastExpr"))
    if node.get("kind") == "ArraySubscriptExpr" and node.get("inner"):
        node = _under(node["inner"][0], ("ParenExpr", "ImplicitCastExpr"))
    if node.get("kind") != "DeclRefExpr":
        return None
    ref = node.get("referencedDecl") or {}
    return ref.get("name") if ref.get("kind") == "VarDecl" else None


def _has_error(node: dict) -> bool:
    """True if clang could not build part of this expression: it leaves a RecoveryExpr where the error was."""
    stack = [node]
    while stack:
        n = stack.pop()
        if n.get("kind") == "RecoveryExpr" or _qual(n) == "<dependent type>":
            return True
        stack.extend(_children(n))
    return False


def _function_reference(node: dict):
    """(name, cast type) when the expression names a function, through implicit casts, parentheses and C casts (cast
    type: the outermost C cast's type, or None); else None."""
    cast = None
    while node:
        kind = node.get("kind")
        if kind == "DeclRefExpr":
            ref = node.get("referencedDecl") or {}
            return (ref.get("name"), cast) if ref.get("kind") == "FunctionDecl" else None
        if kind == "CStyleCastExpr":
            cast = cast or _qual(node)
        elif kind not in ("ImplicitCastExpr", "ParenExpr"):
            return None
        node = node["inner"][0] if node.get("inner") else None
    return None


def _chain_entry(node: dict, i: int) -> tuple:
    """What node does with the value of its child i, for the chain that result_findings reads: ("paren",) for a node
    that passes the value on unchanged, ("cast", cast kind, type), ("binary", operator, i, the other operand's
    constant or None), ("store", operator, the type of the place) for the right side of = or of a compound
    assignment such as |=, ("unary", operator), or ("other", kind)."""
    kind = node.get("kind")
    if kind == "ParenExpr" or (kind == "BinaryOperator" and node.get("opcode") == "," and i == 1) or \
            (kind == "ConditionalOperator" and i > 0):
        return ("paren",)
    if kind in ("ImplicitCastExpr", "CStyleCastExpr"):
        return ("cast", node.get("castKind"), _desugared(node))
    if (kind == "BinaryOperator" and node.get("opcode") == "=" or kind == "CompoundAssignOperator") and i == 1:
        return ("store", node.get("opcode"), _desugared(node))      # the type of the place the value is stored in
    if kind == "BinaryOperator":
        children = _children(node)
        return ("binary", node.get("opcode"), i, _constant(children[1 - i]) if len(children) == 2 else None)
    if kind == "UnaryOperator":
        return ("unary", node.get("opcode"))
    return ("other", kind)


def _use_tag(use) -> str:
    """How a function uses one of its parameters, in a word or two, from the expression the parameter appears in."""
    if use == "argument":
        return "passed on"
    if not isinstance(use, tuple):
        return "other"
    if use[0] in ("implicit cast", "cast") and use[1] == "IntegralToPointer":
        return "cast to a pointer"
    if use[0] == "binary":
        if use[1] == "=":
            return "stored" if use[2] == 1 else "assigned"
        if use[1] in ("==", "!=", "<", ">", "<=", ">="):
            return "compared"
        return "tested" if use[1] in ("&&", "||") else "arithmetic"
    return {"return": "returned", "init": "copied", "unary": "arithmetic", "subscript": "index",
            "condition": "tested"}.get(use[0], "other")


class _ReadFirst(Exception):
    """The parameter can be read before it is written (WrittenFirst)."""


# Statements that WrittenFirst follows one by one; every other node is an expression.
_STATEMENTS = {"CompoundStmt", "DeclStmt", "NullStmt", "IfStmt", "WhileStmt", "DoStmt", "ForStmt", "SwitchStmt",
               "CaseStmt", "DefaultStmt", "LabelStmt", "GotoStmt", "BreakStmt", "ContinueStmt", "ReturnStmt",
               "AttributedStmt", "IndirectGotoStmt"}


def _meet(a, b):
    """Where two paths join: written only if written on both. None stands for 'no path comes here'."""
    if a is None:
        return b
    if b is None:
        return a
    return a and b


def _case_value(node: dict):
    """The value of a case label's constant (its ConstantExpr), or None when the tool cannot tell."""
    if node.get("value") is not None:
        try:
            return int(node["value"])
        except ValueError:
            return None
    k = _constant(node.get("inner", [{}])[0] if node.get("inner") else {})
    return k[1] if k and k[0] in ("zero", "int") else None


class WrittenFirst:
    """Whether a function writes a parameter before it can read it, on every path through its body: the function
    then uses the parameter as a local variable, and whatever the caller passes there (or leaves out) does not matter.
    A plain definite-assignment check over clang's syntax tree. Every mention of the parameter other than the left
    side of a plain '=' counts as a read (also &p, p++ and sizeof p). An assignment inside one side of &&, || or ?:
    counts only where both sides make it. A loop body may run no time at all, so what it writes does not count after
    the loop. goto is followed to its label. With `switch_on` = (the id of a parameter q, a value), a switch whose
    condition is q itself enters only the case of that value (or default, when no case has it): used when every
    call that matters passes q as a constant and the function never writes q. Anything the check cannot follow
    (a computed goto) counts as a read."""

    OTHER = "other"          # a value that matches no case label

    def __init__(self, body: dict, param_id: str, switch_on: tuple | None = None):
        self.body, self.pid, self.switch_on = body, param_id, switch_on

    def holds(self) -> bool:
        labels: dict = {}
        for _ in range(12):                       # goto: run until what each label receives stays the same
            self.label_in, self.goto_out, self.breaks, self.switches = labels, {}, [], []
            try:
                self.node(self.body, False)
            except _ReadFirst:
                return False
            except RecursionError:
                return False
            if self.goto_out == labels:
                return True
            labels = dict(self.goto_out)
        return False

    def _is_param(self, n: dict) -> bool:
        n = _under(n, ("ParenExpr", "ImplicitCastExpr"))
        return n.get("kind") == "DeclRefExpr" and (n.get("referencedDecl") or {}).get("id") == self.pid

    def node(self, n: dict, s):
        """The state after node n, given the state s before it: True written, False not written, None no path."""
        kind = n.get("kind")
        if not kind:
            return s
        ch = _children(n)
        if kind in _STATEMENTS:
            return self.statement(n, kind, ch, s)
        if kind == "DeclRefExpr":
            if (n.get("referencedDecl") or {}).get("id") == self.pid and s is False:
                raise _ReadFirst
            return s
        if kind == "BinaryOperator" and n.get("opcode") == "=" and len(ch) == 2 and self._is_param(ch[0]):
            s = self.node(ch[1], s)
            return None if s is None else True
        if kind == "BinaryOperator" and n.get("opcode") in ("&&", "||") and len(ch) == 2:
            s = self.node(ch[0], s)
            self.node(ch[1], s)
            return s
        if kind == "ConditionalOperator" and len(ch) == 3:
            s = self.node(ch[0], s)
            return _meet(self.node(ch[1], s), self.node(ch[2], s))
        if kind == "BinaryConditionalOperator":
            for c in ch:
                self.node(c, s)
            return s
        for c in ch:
            s = self.node(c, s)
        return s

    def statement(self, n: dict, kind: str, ch: list, s):
        if kind in ("CompoundStmt", "DeclStmt", "AttributedStmt"):
            for c in ch:
                s = self.node(c, s)
            return s
        if kind == "NullStmt":
            return s
        if kind == "IfStmt":
            s = self.node(ch[0], s)
            then = self.node(ch[1], s) if len(ch) > 1 else s
            other = self.node(ch[2], s) if len(ch) > 2 else s
            return _meet(then, other)
        if kind in ("WhileStmt", "ForStmt", "DoStmt"):
            parts = n.get("inner", ())
            if kind == "WhileStmt":
                cond, body, before = parts[0], parts[1], ()
            elif kind == "DoStmt":
                body, cond, before = parts[0], parts[1], ()
            else:                                 # init, condition variable, condition, increment, body
                before, cond, body = parts[0:2], parts[2], parts[4]
                for c in before:
                    s = self.node(c, s)
            s = self.node(cond, s) if kind != "DoStmt" else s
            self.breaks.append([])
            self.node(body, s)
            self.breaks.pop()
            if kind == "ForStmt":
                self.node(parts[3], s)            # the increment, with what is surely written before the loop
            if kind == "DoStmt":
                self.node(cond, s)
            return s
        if kind == "SwitchStmt":
            s = self.node(ch[0], s)
            value = None                           # None: every case can be entered
            if self.switch_on and _tests_param(ch[0], self.switch_on[0]):
                value = self.switch_on[1]
            cases = self._case_values(ch[1]) if len(ch) > 1 else []
            known = value is not None and value in cases
            # default is entered when no case has the value (or a case's value is unknown); the switch is left at
            # once when there is no default and no case has the value
            self.switches.append({"entry": s, "value": value, "default": not known or None in cases})
            self.breaks.append([])
            out = self.node(ch[1], None) if len(ch) > 1 else None
            exits = self.breaks.pop() + [out]
            self.switches.pop()
            if not (len(ch) > 1 and self._has_default(ch[1])) and not known:
                exits.append(s)
            result = None
            for e in exits:
                result = _meet(result, e)
            return result
        if kind == "CaseStmt":
            sw = self.switches[-1] if self.switches else {"entry": s, "value": None, "default": True}
            if n.get("caseStmtIsGNURange") or len(ch) > 2:
                entry = sw["entry"]                # a range: entered, whatever the value
            else:
                v = _case_value(ch[0]) if ch else None
                entry = sw["entry"] if sw["value"] is None or v is None or v == sw["value"] else None
            return self.node(ch[-1], _meet(s, entry)) if len(ch) > 1 else _meet(s, entry)
        if kind == "DefaultStmt":
            sw = self.switches[-1] if self.switches else {"entry": s, "default": True}
            entry = sw["entry"] if sw["default"] else None
            return self.node(ch[0], _meet(s, entry)) if ch else _meet(s, entry)
        if kind == "LabelStmt":
            s = _meet(s, self.label_in.get(n.get("declId")))
            return self.node(ch[0], s) if ch else s
        if kind == "GotoStmt":
            target = n.get("targetLabelDeclId")
            if s is not None:
                self.goto_out[target] = _meet(self.goto_out[target], s) if target in self.goto_out else s
            return None
        if kind == "BreakStmt":
            if self.breaks:
                self.breaks[-1].append(s)
            return None
        if kind == "ContinueStmt":
            return None
        if kind == "ReturnStmt":
            for c in ch:
                self.node(c, s)
            return None
        raise _ReadFirst                           # IndirectGotoStmt: cannot be followed

    @staticmethod
    def _case_values(body: dict) -> list:
        """The values of the case labels of one switch (not of switches inside it); None for one the tool cannot
        tell, or for a range."""
        out, stack = [], [body]
        while stack:
            n = stack.pop()
            kind = n.get("kind")
            if kind == "SwitchStmt":
                continue
            if kind == "CaseStmt":
                ch = _children(n)
                out.append(None if n.get("caseStmtIsGNURange") or len(ch) > 2 else _case_value(ch[0]) if ch else None)
            stack.extend(_children(n))
        return out

    @staticmethod
    def _has_default(body: dict) -> bool:
        stack = [body]
        while stack:
            n = stack.pop()
            if n.get("kind") == "DefaultStmt":
                return True
            if n.get("kind") != "SwitchStmt":
                stack.extend(_children(n))
        return False


def _tests_param(cond: dict, param_id: str) -> bool:
    """True when a switch's condition is the parameter itself (under implicit conversions and parentheses)."""
    n = _under(cond, ("ParenExpr", "ImplicitCastExpr"))
    return n.get("kind") == "DeclRefExpr" and (n.get("referencedDecl") or {}).get("id") == param_id


def _never_written(body: dict, param_id: str) -> bool:
    """True when a function body never changes a parameter: no assignment to it, no ++ or --, no &p."""
    stack = [body]
    while stack:
        n = stack.pop()
        kind, ch = n.get("kind"), _children(n)
        target = None
        if kind in ("BinaryOperator", "CompoundAssignOperator") and (kind != "BinaryOperator"
                                                                     or n.get("opcode") == "=") and ch:
            target = ch[0]
        elif kind == "UnaryOperator" and n.get("opcode") in ("++", "--", "&") and ch:
            target = ch[0]
        if target is not None:
            t = _under(target, ("ParenExpr", "ImplicitCastExpr"))
            if t.get("kind") == "DeclRefExpr" and (t.get("referencedDecl") or {}).get("id") == param_id:
                return False
        stack.extend(ch)
    return True


def written_first_facts(body: dict, parms: list, reads: list) -> tuple:
    """For a function body: [for each parameter, whether every path writes it before it can read it (WrittenFirst)],
    and for a switch on a parameter that the function never writes, which other parameters are written first when the
    switch gets each value: {"param": its number, "values": {value: [parameter numbers]}, "other": [...]}, or None."""
    ids = [p.get("id") for p in parms]
    first = [bool(reads[i]) and WrittenFirst(body, pid).holds() for i, pid in enumerate(ids)]
    by_value = None
    candidates = [i for i, pid in enumerate(ids) if reads[i] and not first[i]]
    if candidates:
        switched = []                              # parameters some switch tests directly
        stack = [body]
        while stack:
            n = stack.pop()
            if n.get("kind") == "SwitchStmt" and _children(n):
                cond = _under(_children(n)[0], ("ParenExpr", "ImplicitCastExpr"))
                ref = (cond.get("referencedDecl") or {}).get("id") if cond.get("kind") == "DeclRefExpr" else None
                if ref in ids and ids.index(ref) not in switched:
                    switched.append(ids.index(ref))
            stack.extend(_children(n))
        for q in switched:
            if not _never_written(body, ids[q]):
                continue
            values = set()
            stack = [body]
            while stack:
                n = stack.pop()
                if n.get("kind") == "SwitchStmt" and len(_children(n)) > 1 and _tests_param(_children(n)[0], ids[q]):
                    values.update(v for v in WrittenFirst._case_values(_children(n)[1]) if v is not None)
                stack.extend(_children(n))
            table = {}
            for v in sorted(values) + [WrittenFirst.OTHER]:
                table[v] = [i for i in candidates if i != q and WrittenFirst(body, ids[i], (ids[q], v)).holds()]
            if any(table.values()):
                by_value = {"param": q, "values": {v: ps for v, ps in table.items() if v != WrittenFirst.OTHER},
                            "other": table[WrittenFirst.OTHER]}
                break
    return first, by_value


class AstReader:
    """Collects what the checker needs from one file's clang JSON AST: the function definitions in the file, the calls
    they make, the extern variables the file declares and the lines that use them, and its typedefs (to tell what s32
    or u64 stands for)."""

    def __init__(self, rel: str, source: bytes):
        self.rel = rel
        self.source = source
        self.line_starts = [0] + [m.end() for m in re.finditer(rb"\n", source)]
        self.typedefs: dict = {}
        self.definitions: list = []
        self.calls: list = []
        self.externs: list = []
        self.param_index: dict = {}       # id of a ParmVarDecl -> (definition, parameter number)
        self.extern_ids: dict = {}        # id of an extern variable's declaration -> its name
        self.header_externs: dict = {}    # extern variables a header declares: name -> type
        self.var_uses = defaultdict(list)  # extern variable -> [(line, the function that uses it)]
        self.records: dict = {}           # "struct NAME" or an unnamed struct's type as clang prints it -> its id
        self.record_defs: dict = {}       # id -> (union?, [field types], whether the tool can lay it out)

    # -- Locations. Clang gives each a byte offset in its file; one without "includedFrom" lies in the file itself.
    @staticmethod
    def _offset(loc) -> int | None:
        if not loc:
            return None
        loc = loc.get("expansionLoc", loc)         # in a macro: where the macro is used
        if "offset" not in loc or "includedFrom" in loc:
            return None
        return loc["offset"]

    def _line(self, node: dict, key: str = "loc") -> int | None:
        """The line of a node's location (key "loc"), or of where its source range begins (key "range")."""
        loc = (node.get("range") or {}).get("begin") if key == "range" else node.get("loc")
        offset = self._offset(loc)
        return None if offset is None else bisect.bisect_right(self.line_starts, offset)

    def _text(self, node: dict) -> str:
        r = node.get("range") or {}
        b, e = self._offset(r.get("begin")), self._offset(r.get("end"))
        if b is None or e is None:
            return ""
        end = r["end"].get("expansionLoc", r["end"])
        return " ".join(self.source[b:e + end.get("tokLen", 0)].decode("latin-1").split())[:160]

    # -- The file's top level.
    def read(self, tree: dict) -> None:
        for node in tree.get("inner", ()):
            if node.get("kind") == "TypedefDecl":
                self.typedefs[node.get("name")] = _typedef_target(node)
                self._unnamed_record(node)
            elif node.get("kind") == "RecordDecl":
                self._record(node)
            extern = node.get("kind") == "VarDecl" and node.get("storageClass") == "extern"
            if extern:
                self.extern_ids[node.get("id")] = node.get("name")
            if self._line(node) is None:
                if extern:                          # declared in a header: its uses in this file are seen below
                    self.header_externs.setdefault(node.get("name"), _qual(node))
                continue                            # declared in a header, or by clang itself
            if node.get("kind") == "FunctionDecl":
                self._function(node)
            elif extern:
                self.externs.append({"name": node.get("name"), "type": _qual(node), "line": self._line(node)})
            elif node.get("kind") == "VarDecl":     # a variable's initialiser can use an extern variable too
                self._initialiser_uses(node)

    # -- Structs and unions, for the layout of a struct passed or returned by value (layout below).
    def _record(self, node: dict) -> None:
        if not node.get("completeDefinition"):
            return
        fields, plain, last_unnamed = [], True, None
        for c in _children(node):
            kind = c.get("kind", "")
            if kind == "RecordDecl":
                self._record(c)
                if not c.get("name"):
                    last_unnamed = c.get("id")
            elif kind == "FieldDecl":
                plain = plain and not c.get("isBitfield")
                fields.append(_qual(c))
                if last_unnamed is not None and ("(unnamed " in _qual(c) or "(anonymous " in _qual(c)):
                    self.records.setdefault(_clean(_qual(c)), last_unnamed)
            elif kind.endswith("Attr"):                 # packed, aligned: the tool does not lay those out
                plain = False
        self.record_defs[node.get("id")] = (node.get("tagUsed") == "union", fields, plain)
        if node.get("name"):
            self.records[f"{node.get('tagUsed', 'struct')} {node.get('name')}"] = node.get("id")

    def _unnamed_record(self, node: dict) -> None:
        """typedef struct { ... } Q: the struct has no name of its own; clang 18 calls its type "struct Q" or "Q"
        (older versions "struct (unnamed struct at FILE:LINE:COL)"), and the typedef holds the struct's id."""
        stack = list(_children(node))
        while stack:
            n = stack.pop()
            decl = n.get("ownedTagDecl") or n.get("decl") or {}
            if decl.get("kind") == "RecordDecl":
                if not decl.get("name"):
                    for key in (node.get("name"), _qual(node), _desugared(node)):
                        if key:
                            self.records.setdefault(_clean(key), decl.get("id"))
                return
            stack.extend(_children(n))

    def layout(self, t: str, depth: int = 0):
        """How the PC lays out a value of type t: (bytes, alignment, ((offset, kind, bytes), ...)) with kind i for an
        integer, f for a float or double and p for a pointer, or None when the tool cannot tell (a bitfield, a packed
        or aligned struct, a type it does not know). Two values with the same layout travel alike in a call."""
        if depth > 16 or not t:
            return None
        t = _clean(t)
        for _ in range(10):
            if t not in self.typedefs or self.typedefs[t] == t:
                break
            t = _clean(self.typedefs[t])
        if "(*" in t:                                   # a function pointer, or an array of them
            m = re.search(r"\(\*\s*((?:\[\d+\])*)\s*\)", t)
            count = 1
            for dim in re.findall(r"\d+", m.group(1)) if m else ():
                count *= int(dim)
            return (8 * count, 8, tuple((8 * i, "p", 8) for i in range(count))) if m else None
        m = re.match(r"^(.*?)\s*((?:\[\d*\])+)$", t)
        if m:                                           # an array: its elements one after another
            count = 1
            for dim in re.findall(r"\[(\d*)\]", m.group(2)):
                count *= int(dim) if dim else 0
            element = self.layout(m.group(1), depth + 1)
            if element is None:
                return None
            size, align, items = element
            return (size * count, align, tuple((size * i + o, k, s) for i in range(count) for o, k, s in items))
        if t.endswith("*"):
            return (8, 8, ((0, "p", 8),))
        kind = type_class(t, {})
        if kind[0] in "iqL":
            return (kind[1], kind[1], ((0, "i", kind[1]),))
        if kind[0] in "fd" and t in ("float", "double"):
            return (kind[1], kind[1], ((0, "f", kind[1]),))
        rid = self.records.get(t)
        if rid is None or rid not in self.record_defs:
            return None
        union, fields, plain = self.record_defs[rid]
        if not plain:
            return None
        offset, align, items = 0, 1, []
        for ft in fields:
            sub = self.layout(ft, depth + 1)
            if sub is None:
                return None
            size, a, inner = sub
            start = 0 if union else (offset + a - 1) // a * a
            items += [(start + o, k, s) for o, k, s in inner]
            offset = max(offset, size) if union else start + size
            align = max(align, a)
        return ((offset + align - 1) // align * align, align, tuple(sorted(items)))

    def is_record(self, t: str) -> bool:
        """Whether t is a struct or union type that this file defines, also through a typedef of a struct with no
        tag of its own (typedef struct { ... } Name), which type_class() cannot see and calls "?"."""
        if not t:
            return False
        t = _clean(t)
        for _ in range(10):
            if t not in self.typedefs or self.typedefs[t] == t:
                break
            t = _clean(self.typedefs[t])
        return self.records.get(t) is not None

    def _initialiser_uses(self, node: dict) -> None:
        stack = list(_children(node))
        while stack:
            n = stack.pop()
            ref = (n.get("referencedDecl") or {}) if n.get("kind") == "DeclRefExpr" else {}
            if ref.get("kind") == "VarDecl" and ref.get("id") in self.extern_ids:
                self.var_uses[ref.get("name")].append((self._line(n, "range") or self._line(node), ""))
            stack.extend(_children(n))

    def _function(self, node: dict) -> None:
        inner = node.get("inner", ())
        parms = [c for c in inner if c.get("kind") == "ParmVarDecl"]
        body = next((c for c in inner if c.get("kind") == "CompoundStmt"), None)
        alias = next((c.get("aliasee") for c in inner if c.get("kind") == "AliasAttr"), None)
        if body is None and alias is None:
            return                                  # a declaration: each call keeps the type it saw
        d = {"name": node.get("name"), "file": self.rel, "line": self._line(node), "type": _qual(node),
             "static": node.get("storageClass") == "static", "alias": alias, "variadic": bool(node.get("variadic")),
             "params": [(_qual(p), _desugared(p), p.get("name") or "") for p in parms],
             "reads": [0] * len(parms), "uses": [Counter() for _ in parms]}
        self.definitions.append(d)
        d["written_first"], d["by_value"] = [False] * len(parms), None
        if body is not None:
            for i, p in enumerate(parms):
                self.param_index[p.get("id")] = (d, i)
            self._walk(body, d["name"], {"discarded": False, "use": None})
            d["written_first"], d["by_value"] = written_first_facts(body, parms, d["reads"])

    # -- Function bodies. ctx says whether the node's value is discarded and how its parent uses it.
    def _walk(self, node: dict, caller: str, ctx: dict) -> None:
        kind = node.get("kind")
        if kind == "CallExpr":
            self._call(node, caller, ctx)
        elif kind == "RecoveryExpr":
            self._failed_call(node, caller)
        elif kind == "DeclRefExpr":
            ref = node.get("referencedDecl") or {}
            if ref.get("kind") == "ParmVarDecl" and ref.get("id") in self.param_index:
                d, i = self.param_index[ref["id"]]
                d["reads"][i] += 1
                d["uses"][i][_use_tag(ctx["use"])] += 1
            elif ref.get("kind") == "VarDecl" and ref.get("id") in self.extern_ids:
                line = self._line(node, "range")
                if line is not None:
                    self.var_uses[ref.get("name")].append((line, caller))
        elif kind == "VarDecl" and node.get("storageClass") == "extern":
            self.extern_ids[node.get("id")] = node.get("name")
            self.externs.append({"name": node.get("name"), "type": _qual(node), "line": self._line(node)})
        elif kind == "TypedefDecl":
            self.typedefs[node.get("name")] = _typedef_target(node)
        children = _children(node)
        for i, child in enumerate(children):
            self._walk(child, caller, self._child_context(node, i, len(children), ctx))

    @staticmethod
    def _child_context(node: dict, i: int, count: int, ctx: dict) -> dict:
        """The context of child i of node: whether its value is discarded, how node uses it ("use"), and the chain of
        what the nodes above do with it, nearest first (for result_findings' low_bits_use)."""
        out = AstReader._use_context(node, i, count, ctx)
        out["chain"] = (_chain_entry(node, i),) + ctx.get("chain", ())[:7]
        return out

    @staticmethod
    def _use_context(node: dict, i: int, count: int, ctx: dict) -> dict:
        kind, same = node.get("kind"), dict(ctx)
        if kind == "ParenExpr":
            return same
        if kind == "ImplicitCastExpr":
            cast = node.get("castKind")
            return same if cast in ("LValueToRValue", "NoOp") else \
                {"discarded": ctx["discarded"], "use": ("implicit cast", cast, _desugared(node))}
        if kind == "CStyleCastExpr":
            return {"discarded": _desugared(node) == "void", "use": ("cast", node.get("castKind"), _desugared(node))}
        if kind == "BinaryOperator" and node.get("opcode") == ",":
            return {"discarded": True, "use": None} if i == 0 else same
        if kind == "ConditionalOperator":
            return {"discarded": False, "use": ("condition",)} if i == 0 else same
        use = {"BinaryOperator": ("binary", node.get("opcode"), i), "UnaryOperator": ("unary", node.get("opcode")),
               "ReturnStmt": ("return",), "VarDecl": ("init", _desugared(node)),
               "ArraySubscriptExpr": ("subscript",)}.get(kind)
        if kind == "CallExpr":
            use = None if i == 0 else "argument"
        return {"discarded": _discards(kind, i, count), "use": use}

    def _argument(self, a: dict) -> dict:
        """One argument: its type as passed, the type written before implicit conversions, those conversions, a
        literal value, a cast the caller wrote, its text, and whether clang could build it."""
        conversions, e = [], a
        while e.get("kind") == "ImplicitCastExpr" and e.get("inner"):
            if e.get("castKind") != "LValueToRValue":
                conversions.append(e.get("castKind"))
            e = e["inner"][0]
        written = _under(e, ("ParenExpr",))
        cast = None
        if written.get("kind") == "CStyleCastExpr" and written.get("inner"):
            cast = (written.get("castKind"), _desugared(written["inner"][0]))
        return {"passed": _desugared(a), "written": _desugared(e), "conversions": conversions,
                "constant": _constant(a), "cast": cast, "text": self._text(a), "error": _has_error(a),
                "cast_pointers": _cast_pointers(e), "variable": _variable(e)}

    def _call(self, node: dict, caller: str, ctx: dict) -> None:
        inner, line = node.get("inner", ()), self._line(node, "range")
        if not inner or line is None:
            return
        ref = _function_reference(inner[0])
        c = {"caller": caller, "line": line, "discarded": ctx["discarded"], "use": ctx["use"],
             "chain": ctx.get("chain", ()), "args": [self._argument(a) for a in inner[1:]], "text": self._text(node),
             "callee": None}
        if ref is None:                                   # through a function pointer
            c.update(how="indirect", view=_desugared(inner[0]), table=self._table_read(inner[0]),
                     base=self._first_name(inner[0]))
        elif ref[1]:                                      # through a C cast of the function's name
            c.update(how="cast", callee=ref[0], view=ref[1])
        else:                                             # the type of the declaration the call sees
            c.update(how="direct", callee=ref[0], view=_qual(_under(inner[0], ("ImplicitCastExpr", "ParenExpr"))))
        c["error"] = any(a["error"] for a in c["args"]) or _has_error(inner[0])
        self.calls.append(c)

    def _failed_call(self, node: dict, caller: str) -> None:
        """A call clang could not build (too few arguments, for example) is a RecoveryExpr that holds the function
        and the arguments. It is kept as a call that cannot be rated."""
        inner, line = node.get("inner", ()), self._line(node, "range")
        ref = _function_reference(inner[0]) if inner else None
        if ref is not None and line is not None:
            self.calls.append({"caller": caller, "line": line, "how": "direct", "callee": ref[0], "view": "",
                               "discarded": True, "use": None, "args": [], "text": self._text(node), "error": True})

    @staticmethod
    def _first_name(node: dict) -> str | None:
        stack = [node]
        while stack:
            n = stack.pop()
            if n.get("kind") == "DeclRefExpr":
                return (n.get("referencedDecl") or {}).get("name")
            stack.extend(reversed(_children(n)))
        return None

    def _table_read(self, callee: dict) -> str | None:
        """For a call through a function pointer: why that pointer cannot be right on the PC, if it is made from an
        integer, or read through a pointer to integers (u8 *, s32 *: on the N64 a table of 4-byte entries, which a
        64-bit pointer does not fit); else None."""
        stack = [callee]
        while stack:
            n = stack.pop()
            inner = _children(n)
            if n.get("kind") in ("ImplicitCastExpr", "CStyleCastExpr") and inner:
                to, frm = _desugared(n), _desugared(inner[0])
                if "(*" in to and n.get("castKind") == "IntegralToPointer":
                    return f"makes the function pointer from the integer {self._text(inner[0])} ({frm})"
                if "(**)" in to and n.get("castKind") == "BitCast" and frm.endswith("*") \
                        and type_class(frm[:-1], self.typedefs)[0] in "iqL":
                    return f"reads the function pointer through a {frm}, at {self._text(inner[0])}"
            stack.extend(inner)
        return None

    # -- The result, with every type sorted into its kind.
    def facts(self) -> dict:
        td = self.typedefs
        for d in self.definitions:
            ret, plist = split_function_type(d["type"])
            d.update(ret=ret, ret_class=type_class(ret, td), uses=[dict(u) for u in d["uses"]],
                     knr=split_parameters(plist) is None and len(d["params"]) > 0,
                     param_classes=[type_class(desugared, td) for _, desugared, _ in d["params"]])
            d["param_layouts"] = [self.layout(qual) if k[0] in "s?" else None
                                  for (qual, _, _), k in zip(d["params"], d["param_classes"])]
            d["ret_layout"] = self.layout(ret) if d["ret_class"][0] in "s?" else None
            if d["ret_class"][0] == "?" and self.is_record(ret):     # typedef struct { ... } Name: a struct result
                d["ret_class"] = ("s", 0, "")
        for c in self.calls:
            ret, plist = split_function_type(c["view"])
            c["view_ret_class"] = type_class(ret, td) if plist is not None else ("i", 4, "s")
            c["view_ret_layout"] = self.layout(ret) if c["view_ret_class"][0] in "s?" else None
            if c["view_ret_class"][0] == "?" and self.is_record(ret):
                c["view_ret_class"] = ("s", 0, "")
            c["view_variadic"] = (split_parameters(plist) or [""])[-1] == "..."
            for a in c["args"]:
                a["class"] = type_class(a["passed"], td)
                a["layout"] = self.layout(a["passed"]) if a["class"][0] in "s?" else None
                a["float_storage"] = any(t.endswith("*") and type_class(t[:-1], td)[0] in "fd"
                                         for t in a.pop("cast_pointers"))
            use = c["use"]
            c["use_class"] = type_class(use[2], td) if isinstance(use, tuple) and len(use) > 2 \
                and isinstance(use[2], str) else None
            c["chain"] = [(e[0], e[1], type_class(e[2], td)) if e[0] in ("cast", "store") else e
                          for e in c.get("chain", ())]
        for v in self.externs:
            v["view"] = extern_view(v["type"], td)
        return {"file": self.rel, "definitions": self.definitions, "calls": self.calls, "externs": self.externs,
                "uses": {name: sorted(set(uses)) for name, uses in self.var_uses.items()},
                "header_externs": self.header_externs}


def extern_view(qual: str, typedefs: dict) -> str:
    """An extern variable's type in a form in which two files' declarations can be compared: typedefs resolved to the
    fixed-size names (s32, u8 ...), array sizes dropped, 'struct:NAME' for a struct, 'fnptr/...' for a function
    pointer."""
    scalar = {"signed char": "s8", "char": "s8", "unsigned char": "u8", "short": "s16", "unsigned short": "u16",
              "int": "s32", "unsigned int": "u32", "long long": "s64", "unsigned long long": "u64", "float": "f32",
              "double": "f64", "long": "long", "unsigned long": "ulong", "_Bool": "u8"}
    shape = re.compile(r"^(.*?)\s*((?:\*|\s)*)((?:\[[^\]]*\])*)$")    # base type, stars, array brackets
    t = _clean(qual)
    if re.search(r"\(\s*\*", _ANONYMOUS.sub("", t)):
        return "fnptr/" + t
    m = shape.match(t)
    base, stars, arrays = m.group(1).strip(), m.group(2).replace(" ", ""), re.sub(r"\[[^\]]*\]", "[]", m.group(3))
    for _ in range(8):
        if base not in typedefs:
            break
        target = _clean(typedefs[base])
        if re.match(r"(?:struct|union) \((?:unnamed|anonymous) ", target):
            base = "struct:" + base               # a typedef of an unnamed struct: the typedef's name tells it apart
            break
        mm = shape.match(target)
        base = mm.group(1).strip()
        stars = mm.group(2).replace(" ", "") + stars
        arrays += re.sub(r"\[[^\]]*\]", "[]", mm.group(3))
    if _ANONYMOUS.search(base):                    # an unnamed struct: where it is written tells it apart
        base = "struct:anonymous@" + base.split(" at ")[-1].rstrip(")")
    base = scalar.get(base, base)
    if re.match(r"(?:struct|union) ", base):
        base = "struct:" + base.split(" ", 1)[1]
    return base + stars + arrays


def read_file(job: tuple) -> dict:
    """Runs clang on one file and returns its facts (each worker process runs this). With n64 set, clang also reads
    the file's N64 view, and each call's arguments get what the N64 view does with them (pair_with_n64). renames:
    the functions include/port.h renames for the PC (pc_renames)."""
    clang, root, rel, n64, renames = job
    sys.setrecursionlimit(20000)
    source = (Path(root) / rel).read_bytes()
    # Run in the decompilation's folder on the relative path, as the PC_FLAGS' -Iinclude needs; clang then names
    # files by relative paths too (in "struct (unnamed struct at src/x.c:8:8)", for example).
    tree, stderr = _syntax_tree(clang, root, rel, [CLANG_TARGET, *PC_FLAGS])
    if tree is None:
        return {"file": rel, "failed": stderr[-1500:] or "no syntax tree"}
    reader = AstReader(rel, source)
    reader.read(tree)
    facts = reader.facts()
    facts["errors"] = re.findall(r"^" + re.escape(rel) + r":(\d+):\d+: error: (.*)$", stderr, re.M)
    if n64:
        n64_tree, n64_stderr = _syntax_tree(clang, root, rel, [N64_TARGET, *N64_FLAGS])
        if n64_tree is None:
            facts["n64_failed"] = n64_stderr[-1500:] or "no syntax tree"
        else:
            n64_reader = AstReader(rel, source)
            n64_reader.read(n64_tree)
            facts["n64_unpaired"] = pair_with_n64(facts["calls"], n64_reader.facts()["calls"], renames)
    return facts


def _syntax_tree(clang: str, root: str, rel: str, flags: list) -> tuple:
    """(clang's JSON syntax tree of one file, or None, and clang's messages)."""
    proc = subprocess.run([clang, *flags, *DUMP_FLAGS, rel], cwd=root, capture_output=True)
    stderr = proc.stderr.decode("utf-8", "replace")
    try:
        return json.loads(proc.stdout), stderr
    except ValueError:
        return None, stderr


def pair_with_n64(calls: list, n64_calls: list, renames: dict | None = None) -> list:
    """Gives each call of the PC view the N64 view's facts of its arguments: for each argument, whether the N64 view
    converts it from an integer to a float or from a float to an integer, and its kind there (KIND_WORDS). A call is
    paired with the N64 call to the same function from the same function on the same line (in the order they come on
    that line); a call with no such partner, as in an #ifdef TARGET_PC block, is paired by its place among the calls
    to that function from that function, when both views make the same number of them. Otherwise, and for an argument
    the N64 call does not have, the facts are None. A function that include/port.h renames for the PC (renames: {N64
    name: PC name}, bzero to port_bzero) has its N64 name in the N64 view, and is paired under its PC name. Returns
    the PC calls left without a partner, as (line, callee)."""
    renames = renames or {}
    on_line, in_function = defaultdict(list), defaultdict(list)
    for c in n64_calls:
        caller, callee = renames.get(c["caller"], c["caller"]), renames.get(c["callee"], c["callee"])
        on_line[(caller, callee, c["line"])].append(c)
        in_function[(caller, callee)].append(c)
    pc_on_line, pc_in_function = defaultdict(int), defaultdict(int)
    pc_count = Counter((c["caller"], c["callee"]) for c in calls)
    unpaired = []
    for c in calls:
        key, line_key = (c["caller"], c["callee"]), (c["caller"], c["callee"], c["line"])
        k, n = pc_on_line[line_key], pc_in_function[key]
        pc_on_line[line_key] += 1
        pc_in_function[key] += 1
        partner = None
        if k < len(on_line.get(line_key, ())):
            partner = on_line[line_key][k]
        elif len(in_function.get(key, ())) == pc_count[key]:
            partner = in_function[key][n]
        if partner is None:
            unpaired.append((c["line"], c["callee"] or f"indirect:{c.get('base')}"))
        for i, a in enumerate(c["args"]):
            b = partner["args"][i] if partner is not None and i < len(partner["args"]) else None
            a["n64"] = None if b is None or b["error"] else \
                {"to_float": "IntegralToFloating" in b["conversions"], "kind": b["class"][0], "passed": b["passed"],
                 "to_integer": "FloatingToIntegral" in b["conversions"]}
    return unpaired


# ---------------------------------------------------------------------------------------------------------------------
# The two calling conventions. Each model gives, for a list of value kinds in order, the place each one travels in.
# ---------------------------------------------------------------------------------------------------------------------
def o32_places(kinds: list) -> list:
    """The N64 (O32): argument words of 4 bytes; an 8-byte value (double, long long) starts on an even word. The first
    four words travel in $a0-$a3, the rest on the stack, except that the first two arguments travel in $f12 and $f14
    when they are floats or doubles and only floats or doubles come before them. A struct is not modelled (None)."""
    places, word, floats_only = [], 0, True
    for index, (kind, _, _) in enumerate(kinds):
        size = 8 if kind in "dq" else 4
        if size == 8 and word % 2:
            word += 1
        if kind in "fd" and index < 2 and floats_only:
            places.append(("$f", 12 + 2 * index))
        elif kind in "s?":
            places.append(None)
        else:
            places.append(("$a", word) if word < 4 else ("N64 stack", word))
        floats_only = floats_only and kind in "fd"
        word += size // 4
    return places


def sysv_places(kinds: list) -> list:
    """The PC (x86-64 System V): integers and pointers in the next of six integer registers, floats and doubles in the
    next of eight xmm registers, the rest on the stack in order. A struct is not modelled (None)."""
    places, gpr, xmm, stack = [], 0, 0, 0
    for kind, _, _ in kinds:
        if kind in "ipqL" and gpr < 6:
            places.append(("gpr", gpr))
            gpr += 1
        elif kind in "fd" and xmm < 8:
            places.append(("xmm", xmm))
            xmm += 1
        elif kind in "ipqLfd":
            places.append(("PC stack", stack))
            stack += 1
        else:
            places.append(None)
    return places


# 64-bit Windows (Microsoft x64): the first four arguments travel in registers by their place in the list (rcx, rdx, r8
# and r9, or xmm0 to xmm3 for floats); every later one has 8 bytes of the stack, of which the caller writes only its
# own type's.
WIN64_REGISTER_ARGUMENTS = 4


def win64_places(kinds: list) -> list:
    """64-bit Windows: each argument by its place in the list, in a register of its kind for the first four, else in
    its own stack slot. A struct is not modelled (None)."""
    places = []
    for n, (kind, _, _) in enumerate(kinds):
        if kind in "ipqL":
            places.append(("gpr", n) if n < WIN64_REGISTER_ARGUMENTS else ("Windows stack", n))
        elif kind in "fd":
            places.append(("xmm", n) if n < WIN64_REGISTER_ARGUMENTS else ("Windows stack", n))
        else:
            places.append(None)
    return places


def sources(args: list, params: list, model) -> list:
    """For each parameter: the number of the argument the caller wrote where the function reads the parameter, None
    when no argument went there, '?' when that place is not modelled."""
    written = {place: i for i, place in enumerate(model(args)) if place is not None}
    return ["?" if place is None else written.get(place) for place in model(params)]


def compare(args: list, params: list, constants: list) -> list:
    """The parameters whose value can differ on the PC from the N64, as (parameter number, code, words)."""
    n64, pc = sources(args, params, o32_places), sources(args, params, sysv_places)
    windows = sources(args, params, win64_places)
    out = []
    for j, p in enumerate(params):
        a64, apc = n64[j], pc[j]
        if a64 == "?" or apc == "?":
            out.append((j, "struct", "a struct passed by value travels differently"))
        elif a64 is None and apc is None:
            if j < len(args):
                out.append((j, "register file", f"argument {j + 1} is {KIND_WORDS[args[j][0]]}, and on both machines "
                                                "it travels in another kind of register than the function reads"))
            else:
                out.append((j, "missing", "gets no argument"))
        elif apc != a64:
            if apc is None:
                words = f"the N64 reads argument {a64 + 1}; the PC reads a register that no argument was put in"
            elif a64 is None:
                words = f"the N64 reads a register that no argument was put in; the PC reads argument {apc + 1}"
            else:
                words = f"the N64 reads argument {a64 + 1}; the PC reads argument {apc + 1}"
            out.append((j, "moved", words))
        else:
            a, kinds = args[a64], args[a64][0] + p[0]
            if kinds == "ip":
                c = constants[a64]
                out.append((j, "null" if c and c[0] == "zero" else "pointer from integer", ""))
            elif kinds == "pi":
                out.append((j, "integer from pointer", ""))
            elif kinds in ("iq", "qi", "iL", "qL"):
                out.append((j, "width", f"the caller passes {KIND_WORDS[a[0]]}, the function reads {KIND_WORDS[p[0]]}"))
            elif a[0] == p[0] == "i":
                if a[1] > p[1]:
                    out.append((j, "narrow", f"the caller passes a {a[1]}-byte integer"))
                elif a[1] == p[1] < 4 and a[2] != p[2]:
                    out.append((j, "narrow", "the caller passes it with the other signedness"))
                elif a[1] < p[1]:
                    out.append((j, "wide", f"the caller passes a {a[1]}-byte integer, the function reads {p[1]} bytes"))
            elif a[0] != p[0] and kinds not in ("Li", "Lq"):
                out.append((j, "bits", f"the caller passes {KIND_WORDS[a[0]]}, the function reads {KIND_WORDS[p[0]]} "
                                       "from the same place"))
    # System V's two kinds of registers can bring an argument to the place where the function reads it, as on the N64,
    # where 64-bit Windows, which goes by the argument's number in the list, brings it another one.
    flagged = {j for j, _, _ in out}
    for j in range(len(params)):
        if j not in flagged and n64[j] == pc[j] and isinstance(pc[j], int) and windows[j] != pc[j]:
            other = "a place that no argument was put in" if windows[j] is None else f"argument {windows[j] + 1}"
            out.append((j, "windows moved", f"on 64-bit Windows the function reads {other}, not argument {pc[j] + 1}"))
    return out


def promote(kind: tuple) -> tuple:
    """A parameter of an old-style (K&R) definition receives its argument promoted: a float as a double, a narrow
    integer as an int."""
    if kind[0] == "f":
        return ("d", 8, "")
    return ("i", 4, "s") if kind[0] == "i" and kind[1] < 4 else kind


# ---------------------------------------------------------------------------------------------------------------------
# Rating a call.
# ---------------------------------------------------------------------------------------------------------------------
def float_conversion(i: int, a: dict, callee: str, float_externs: dict) -> str | None:
    """Why argument i (facts a) reaches the function as another number on the PC than on the N64, when the caller's PC
    declaration converts it from an integer to a float (step 5 at the top of this file); else None. float_externs
    names the extern variables that a file of the set declares as a float, with one such declaration's place."""
    if "IntegralToFloating" not in a["conversions"]:
        return None
    k, n64 = a["constant"], a.get("n64")
    if k and k[0] == "zero":
        return None                                       # 0 and 0.0f have the same bits
    if n64 is not None and n64["to_float"]:
        return None                                       # the N64's declaration converts it too
    if k and k[0] == "int" and (n64 is not None or abs(k[1]) >= 1 << 24):
        # A constant of 2^24 or more is a float's bits: the N64 code passed 0x3F800000 for 1.0f through an s32.
        bits = struct.unpack(">f", (k[1] & 0xFFFFFFFF).to_bytes(4, "big"))[0]
        return (f"argument {i + 1} is the integer {k[1]:#x}, which the declaration turns into the float "
                f"{float(k[1]):.0f}; as a float's bits it is {bits:g}")
    what = f"argument {i + 1} ({a['text'][:40]})"
    if n64 is not None:
        n64_words = f"passes {KIND_WORDS[n64['kind']]} ({n64['passed']})"
        if n64["kind"] in "iqL":
            n64_words = "passes the integer's bits, which the function reads as a float"
        return (f"{what} is an integer ({a['written']}), which the caller's PC declaration of {callee} converts to a "
                f"float by value; the declaration the N64 compiler reads has no float there, so the N64 {n64_words}")
    if a["float_storage"]:
        return (f"{what} reads a float's storage as an integer ({a['written']}), and the caller's declaration "
                "converts that integer to a float by value")
    if a["variable"] in float_externs:
        return (f"{what} reads {a['variable']} as an integer ({a['written']}), but {float_externs[a['variable']]} "
                "declares it as a float, so it holds a float's bits, which the caller's declaration converts to a "
                "float by value")
    return None


def integer_conversion(i: int, a: dict, callee: str) -> str | None:
    """The reverse of float_conversion: why argument i reaches the function as another number on the PC than on the
    N64, when the PC declaration converts it from a float to an integer and the N64's does not; else None. The N64
    code declares the parameter f32 and the function takes an s32: it receives the float's bits (1.0f as 0x3F800000),
    where the PC would pass 1."""
    n64 = a.get("n64")
    if "FloatingToIntegral" not in a["conversions"] or n64 is None or n64["to_integer"] or n64["kind"] not in "fd":
        return None
    if a["constant"] and repr(a["constant"][1]) in ("0", "0.0"):
        return None                                       # 0.0f and 0 have the same bits (-0.0f has not)
    return (f"argument {i + 1} ({a['text'][:40]}) is a float ({a['written']}), which the caller's PC declaration of "
            f"{callee} converts to an integer by value; the declaration the N64 compiler reads passes the float itself")


def call_findings(call: dict, d: dict, float_externs: dict | None = None) -> list:
    """The differences between a call and the definition it reaches, as (class, effect, words): the parameters in
    order, then the result. float_externs: see float_conversion."""
    float_externs = float_externs or {}
    if call["error"]:
        return [("X", NOT_RATED, "clang reported an error inside this call, so the call cannot be read")]
    params = [promote(k) for k in d["param_classes"]] if d["knr"] else d["param_classes"]
    args = [a["class"] for a in call["args"]]
    out = []
    # A definition with variable arguments (...) reads a float among them as a double, and on 64-bit Windows from an
    # integer register; a caller whose declaration has no "..." passes it as a float. (Through a declaration with
    # "..." the caller promotes a float to a double, and compare() sees the double.)
    view_params = split_parameters(split_function_type(call["view"])[1]) if call["view"] else None
    if view_params is not None and d["variadic"] and not call.get("view_variadic"):
        floats = [i for i, a in enumerate(args) if i >= len(params) and a[0] == "f"]
        if floats:
            out.append(("O", WRONG, f"argument {floats[0] + 1} is a float, passed where {d['name']} takes variable "
                                    "arguments (...) and reads a double, but the caller's declaration has no ..."))
    for j, code, words in compare(args, params, [a["constant"] for a in call["args"]]):
        t, _, name = d["params"][j]
        what = f"parameter {j + 1} ({declaration(t, name)})"
        i = sources(args, params, sysv_places)[j]          # the argument the PC function reads it from
        arg = f"argument {i + 1} ({call['args'][i]['text'][:40]})" if isinstance(i, int) else ""
        unused = parameter_unused(call, d, j, args, params)
        if unused:
            out.append(("Z", HARMLESS, f"{what} {unused}"))
        elif code == "struct":
            # A struct passed by value travels alike at both ends when the two types have the same layout on the PC,
            # whatever their names (each game file defines its own structs, often with the same name).
            mine = (call["args"][j].get("layout") or scalar_layout(args[j])) if j < len(args) else None
            theirs = d["param_layouts"][j] or scalar_layout(params[j])
            if j >= len(args):
                out.append(("D", CRASH if params[j][0] == "p" else WRONG, f"{what} gets no argument"))
            elif mine is None or theirs is None:
                out.append(("H", WRONG, f"{what}: a struct passed by value, whose layout the tool cannot read on "
                                        f"{'both sides' if mine is None and theirs is None else 'one side'} "
                                        "(a bitfield, a packed or aligned struct, or a type it does not know), so it "
                                        "cannot tell whether the two sides place it alike"))
            elif mine != theirs:
                out.append(("H", CRASH if pass_mode(mine) != pass_mode(theirs) else WRONG,
                            f"{what}: argument {j + 1} ({call['args'][j]['text'][:40]}) is {layout_words(mine)}, "
                            f"and the function reads {layout_words(theirs)}"
                            + ("; the PC passes the one in registers and the other in memory, or by reference on "
                               "64-bit Windows" if pass_mode(mine) != pass_mode(theirs) else "")))
        elif code == "null":
            if sysv_places(params)[j][0] != "gpr":
                out.append(("A2", CRASH, f"{what} gets a literal 0 on the stack, which leaves the pointer's upper "
                                         "half unset"))
            elif j >= WIN64_REGISTER_ARGUMENTS:
                out.append(("A3", CRASH, f"{what} gets a literal 0, which 64-bit Windows passes on the stack (from "
                                         "the fifth argument on), where the caller writes only 4 of the pointer's 8 "
                                         "bytes"))
            else:
                out.append(("Z", HARMLESS, f"{what} gets a literal 0 in a register: the PC sees NULL"))
        elif code == "pointer from integer":
            a = call["args"][i]
            if "PointerToIntegral" in a["conversions"]:
                source = "a pointer that the caller's declaration turns into an integer"
            elif a["cast"] and a["cast"][0] == "PointerToIntegral":
                source = "a pointer that the caller casts to an integer"
            elif a["constant"] and isinstance(a["constant"][1], int):
                source = f"the integer constant {a['constant'][1]:#x}"
            else:
                source = f"a 32-bit {a['written']}"
            out.append(("A2", CRASH, f"{what} is a pointer, but {arg} is {source}: the function gets a 32-bit value "
                                     "as a 64-bit pointer"))
        elif code == "integer from pointer":
            a = call["args"][i]
            if a["cast"] and a["cast"][0] == "IntegralToPointer" and type_class(a["cast"][1], {})[0] in "iqL":
                out.append(("Z", HARMLESS, f"{arg} is an integer cast to a pointer, and {what} reads it back as an "
                                           "integer"))
            else:
                uses = sorted(u for u in d["uses"][j] if u != "other")
                out.append(("A1", CRASH, f"{arg} is a pointer ({a['written']}); {what} keeps only its low 32 bits"
                                         + (f" (the function's uses: {', '.join(uses)})" if uses else "")))
        elif code in ("moved", "register file"):
            pointer = params[j][0] == "p"
            if any(k[0] in "fd" for k in args + params):
                cls = "C1"
            else:
                cls = "C2" if any(k[0] == "q" for k in params) else "O"
            out.append((cls, CRASH if pointer else WRONG, f"{what}: {words}"))
        elif code == "missing":
            out.append(("D", CRASH if params[j][0] == "p" else WRONG, f"{what} {words}"))
        elif code == "narrow":
            out.append(("F1", CLANG_ONLY, f"{what}: {words}"))
        elif code == "wide":
            out.append(("F3", WRONG, f"{what}: {words}; on 64-bit Windows the bytes past the argument's are unset"))
        elif code == "windows moved":
            out.append(("O", CRASH if params[j][0] == "p" else WRONG, f"{what}: {words}"))
        else:
            out.append(("O", WRONG, f"{what}: {words}"))
    for i, a in enumerate(call["args"]):
        words = float_conversion(i, a, d["name"], float_externs) or integer_conversion(i, a, d["name"])
        if words:
            out.append(("C1", WRONG, words))
    out += result_findings(call, d)
    extra = len(args) - len(params)
    if extra > 0 and not d["variadic"] and not out:
        out.append(("Z", HARMLESS, f"{extra} more argument{'s' if extra > 1 else ''} than the function reads"))
    return out


def parameter_unused(call: dict, d: dict, j: int, args: list, params: list) -> str | None:
    """Why what the caller passes for parameter j does not matter, in words: the function never names it, or reads
    it on no path before writing it (WrittenFirst), or reads it before writing it on no path that a constant argument
    selects through a switch on another parameter that the function never writes; else None."""
    if d["reads"][j] == 0:
        return "is never read"
    if d.get("written_first") and d["written_first"][j]:
        return "is not read on any path before the function writes it: the function uses it as a local variable"
    by_value = d.get("by_value")
    q = by_value["param"] if by_value else None
    if q is None or q == j or q >= len(args) or q >= len(params) or args[q][0] != "i" or params[q][0] != "i" \
            or sources(args, params, o32_places)[q] != q or sources(args, params, sysv_places)[q] != q:
        return None
    k = call["args"][q]["constant"]
    if not k or k[0] not in ("zero", "int"):
        return None
    def fit(value: int, kind: tuple) -> int:          # the value as an integer of that kind holds it
        bits = 8 * kind[1]
        value &= (1 << bits) - 1
        return value - (1 << bits) if kind[2] == "s" and value >= 1 << (bits - 1) else value
    v = fit(k[1], params[q])
    if fit(k[1], args[q]) != v:
        return None                                    # the caller's type changes the constant on the way
    written = by_value["values"][v] if v in by_value["values"] else by_value["other"]
    if j not in written:
        return None
    return (f"is not read before the function writes it, on any path that the constant {v} of parameter {q + 1} "
            f"({d['params'][q][2]}) selects in the function's switch on it")


def scalar_layout(kind: tuple):
    """layout() of a value that is not a struct, from its kind (type_class); None for a struct, void or unknown."""
    if kind[0] in "iqL":
        return (kind[1], kind[1], ((0, "i", kind[1]),))
    if kind[0] in "fd":
        return (kind[1], kind[1], ((0, "f", kind[1]),))
    if kind[0] == "p":
        return (8, 8, ((0, "p", 8),))
    return None


def pass_mode(layout: tuple) -> tuple:
    """How a value of this layout travels as an argument or a result: (in memory with System V, which is past 16
    bytes; by reference with 64-bit Windows, which is any size but 1, 2, 4 and 8 bytes)."""
    return (layout[0] > 16, layout[0] not in (1, 2, 4, 8))


def layout_words(layout: tuple) -> str:
    """A layout in a few words: 'a 36-byte value (9 integers)'."""
    kinds = Counter({"i": "integer", "f": "float", "p": "pointer"}[k] for _, k, _ in layout[2])
    article = "an" if str(layout[0])[0] == "8" or layout[0] in (11, 18) else "a"
    return f"{article} {layout[0]}-byte value (" + ", ".join(plural(n, w) for w, n in sorted(kinds.items())) + ")"


def struct_result(call: dict, d: dict) -> list | None:
    """The finding for a call whose caller or definition has a struct result; None to go on with the other rules
    (a void definition, class E). A struct result that travels in memory comes back through a hidden pointer that the
    caller passes before the first argument: when only one side thinks so, every argument moves and the function
    writes through a pointer the caller never gave, even when the caller ignores the result."""
    seen, defined = call["view_ret_class"], d["ret_class"]
    void = (0, 1, ())
    mine = void if seen[0] == "v" else call.get("view_ret_layout") or scalar_layout(seen)
    theirs = void if defined[0] == "v" else d.get("ret_layout") or scalar_layout(defined)
    if mine is None or theirs is None:
        return [("H", WRONG, "the result is a struct whose layout the tool cannot read on "
                             f"{'both sides' if mine is None and theirs is None else 'one side'} (a bitfield, a "
                             "packed or aligned struct, or a type it does not know), so it cannot tell whether it "
                             "comes back alike")]
    hidden = (lambda lay: (False, False) if lay == void else pass_mode(lay))
    if hidden(mine) != hidden(theirs):
        return [("H", CRASH, f"the result: the caller reads {layout_words(mine) if mine != void else 'nothing'}, "
                             f"the function returns {layout_words(theirs) if theirs != void else 'nothing'}; one "
                             "side passes a hidden pointer for it and the other does not, so the arguments move and "
                             "the function writes where the caller did not ask")]
    if call["discarded"] or seen[0] == "v":
        return []
    if defined[0] == "v":
        return None
    if mine == theirs:
        return []
    return [("H", WRONG, f"the result: the caller reads {layout_words(mine)}, the function returns "
                         f"{layout_words(theirs)}")]


def result_findings(call: dict, d: dict) -> list:
    """The finding for the call's result, if the caller uses it and reads it differently from the definition."""
    seen, defined = call["view_ret_class"], d["ret_class"]
    if "s" in (seen[0], defined[0]):
        found = struct_result(call, d)
        if found is not None:
            return found
    if call["discarded"] or seen == defined or seen[0] == "v":
        return []
    seen_type = split_function_type(call["view"])[0] or "int"
    if defined[0] == "v":
        if seen[0] == "p":
            return [("E", CRASH, f"the caller uses the result as a pointer ({seen_type}), but {d['name']} returns "
                                 "nothing (void)")]
        return [("E", WRONG, f"the caller uses the result, but {d['name']} returns nothing (void)")]
    if seen[0] in "iqL" and defined[0] == "p":
        return [("B", CRASH, f"the function returns a pointer ({d['ret']}); the caller reads it as {seen_type}")]
    if seen[0] == "p" and defined[0] in "iqL":
        # Converted straight back to an integer (through any number of integer casts, as (s32)(uptr)f() writes
        # it): once one of those integers is no wider than the result, only the bits the function set are left.
        casts = [e for e in call.get("chain", ()) if e[0] != "paren"
                 and not (e[0] == "cast" and e[1] in ("NoOp", "LValueToRValue"))]
        narrowest = None
        for n, e in enumerate(casts):
            if e[0] != "cast" or e[1] != ("PointerToIntegral" if n == 0 else "IntegralCast") or e[2][0] not in "iqL":
                break
            narrowest = e[2][1] if narrowest is None else min(narrowest, e[2][1])
        if narrowest is not None and narrowest <= defined[1]:
            return [("B", HARMLESS, f"the function returns {d['ret']}; the caller reads it as a pointer "
                                    f"({seen_type}) but converts it straight back to an integer of {narrowest} "
                                    "bytes, which keeps only the bits the function set")]
        return [("B", CRASH, f"the function returns {d['ret']}; the caller reads it as a pointer ({seen_type})")]
    if seen[0] == defined[0] == "i":
        if defined[1] < seen[1] or (defined[1] == seen[1] < 4 and defined[2] != seen[2]):
            how = low_bits_use(call.get("chain", ()), defined[1])
            if how:
                return [("F2", HARMLESS, f"the {d['ret']} result is read as {seen_type} and {how}")]
            return [("F2", WRONG, f"the {d['ret']} result is read as {seen_type} and used at full width: GCC (at any "
                                  "optimisation) and clang at -O1 and above leave the register's upper bits unset")]
        return []
    return [("O", WRONG, f"the function returns {d['ret']}; the caller reads {seen_type}")]


def low_bits_use(chain: list, size: int) -> str | None:
    """How the caller uses a result of `size` bytes that it reads as a wider integer, if only the result's low bytes
    can matter; else None. The chain says what each expression above the call does with its value, nearest first.
    The low bits of +, -, *, &, |, ^, ~ and unary - depend only on the low bits of their operands, so the value can
    pass through them; it then counts when it is converted to an integer of `size` bytes or fewer, stored into one
    (with =, or with a compound assignment whose low bits depend only on the operands' low bits: +=, -=, *=, &=, |=,
    ^=), masked with a constant within those bytes, or shifted left so far that only those bytes are left in a 32-bit
    int."""
    bits, first = 8 * size, True
    for entry in chain:
        kind = entry[0]
        if kind == "paren" or (kind == "cast" and entry[1] in ("NoOp", "LValueToRValue")):
            continue
        if kind == "cast" and entry[1] == "IntegralCast" and entry[2][0] == "i":
            if entry[2][1] <= size:
                return "converted back at once" if first else f"only its low {bits} bits are used"
            first = False      # (an int of 4 bytes or less: the low bits stay where they are)
            continue
        if kind == "binary" and entry[1] in ("+", "-", "*", "|", "^", "&"):
            other = entry[3]
            if entry[1] == "&" and other and other[0] in ("zero", "int") and 0 <= other[1] < 1 << bits:
                return f"only its low {bits} bits are used"
            first = False
            continue
        if kind == "binary" and entry[1] == "<<" and entry[2] == 0 and entry[3] and entry[3][0] == "int" \
                and entry[3][1] >= 32 - bits:
            return f"only its low {bits} bits are used"
        if kind == "unary" and entry[1] in ("-", "~", "+"):
            first = False
            continue
        if kind == "store" and entry[1] in ("=", "+=", "-=", "*=", "&=", "|=", "^=") and entry[2][0] == "i" \
                and entry[2][1] <= size:
            return f"stored into an integer of {entry[2][1]} byte{'s' * (entry[2][1] != 1)}, which keeps only its " \
                   f"low {8 * entry[2][1]} bits"
        return None
    return None




# ---------------------------------------------------------------------------------------------------------------------
# The decompilation's files: which C files to read, where the overlays lie, which functions are SDK code, the
# functions' other names, and the tables of function addresses in the data that the ROM fills.
# ---------------------------------------------------------------------------------------------------------------------
# The list that keeps the tables of function addresses of a set's program for a machine with no ROM (Decomp._tables),
# and how to write it. Each set has its own: the overlays a program has decide which data it holds and which functions
# a table's words reach.
def table_list(set_name: str) -> str:
    return f"port/call_tables_{set_name}.txt"


def table_refresh(set_name: str) -> str:
    return f"python3 tools/port_calls.py --set {set_name} --tables > {table_list(set_name)}"


def table_stale(set_name: str) -> str:
    return f"On a machine with the ROM's data, write it again with {table_refresh(set_name)}, and commit it"


_COMMENT = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)
_IDENTIFIER = re.compile(r"[A-Za-z_]\w*")
# asm/data: a label, the end of a label's block, a line's address ("/* ROM VRAM WORD */"), and its words.
_ASM_LABEL = re.compile(r"\s*(?:glabel|dlabel|jlabel|alabel)\s+([A-Za-z_.$][\w.$]*)")
_ASM_END = re.compile(r"\s*(?:enddlabel|endlabel)\b")
_ASM_ADDRESS = re.compile(r"\s*/\*\s*([0-9A-F]+)(?:\s+([0-9A-F]{8}))?")
_ASM_WORD = re.compile(r"\.word\s+(.*?)\s*$")
MAIN = "main"                                    # the area of the main program, which is always in memory


class Decomp:
    """What the checker reads from the decompilation besides the C: build.json's segments, functions and other names,
    the code the port replaces (Nintendo SDK code and game files), and the tables of function addresses in the data
    that the ROM fills."""

    def __init__(self, root: Path, set_name: str = "match", compare_tables: bool = True, overlays: tuple = None):
        """overlays: only these of the set's overlays, the overlays of one memory configuration
        (memory_configurations(); tools/port_layouts.py checks the set "boot" one configuration at a time)."""
        self.root = root
        for need in ("build.json", "src", "include", "docs/sdk_functions.md"):
            if not (root / need).exists():
                raise Failure(f"{root / need} not found: --decomp must name the decompilation's folder")
        try:
            self.build = json.loads((root / "build.json").read_text(encoding="utf-8"))
        except ValueError as e:
            raise Failure(f"{root / 'build.json'}: not valid JSON ({e})") from None
        self.symbols = self.build.get("symbols", {})              # other names -> address
        self.choices = port_choices(root)
        if set_name not in self.choices["SET_OVERLAYS"]:
            raise Failure(f"tools/port_filelist.py: SET_OVERLAYS has no set {set_name!r} (it has: "
                          f"{', '.join(sorted(self.choices['SET_OVERLAYS']))})")
        self.set_name = set_name
        self.set_overlays = tuple(self.choices["SET_OVERLAYS"][set_name])   # the overlays the set's program has
        self.overlays = self.set_overlays           # those this object reads with: one memory configuration's, if given
        if overlays is not None:
            self.overlays = tuple(ov for ov in self.overlays if ov in overlays)
        self._segments()
        self.at_address = defaultdict(list)                        # address -> function names
        self.function_file = {}                                    # function name -> its C file
        self.function_area = {}                                    # function name -> "main" or "overlay 4"
        self.function_vram = {}
        self.file_area = {}                                        # C file -> the area of its functions
        for f in self.build["functions"]:
            if f["seg"] not in self.seg_area:
                raise Failure(f"build.json: the function {f['name']} is in the segment {f['seg']!r}, which is not a "
                              "code segment")
            file = f.get("c") or f"src/{f['seg']}/{f['name']}.c"
            self.at_address[f["vram"]].append(f["name"])
            self.function_file[f["name"]] = file
            self.function_area[f["name"]] = self.seg_area[f["seg"]]
            self.function_vram[f["name"]] = f["vram"]
            self.file_area.setdefault(file, self.seg_area[f["seg"]])
        self.sdk_files, self.replaced_files = self._replaced()
        # The names include/port.h and include/port_decls.h declare or define as functions (or function-like
        # macros): the only functions a game file may call that no C file of the program defines.
        self.port_names = set()
        for header in ("include/port.h", "include/port_decls.h"):
            if (root / header).is_file():
                text = _COMMENT.sub(" ", (root / header).read_text(encoding="utf-8", errors="replace"))
                self.port_names.update(re.findall(r"\b([A-Za-z_]\w*)\s*\(", text))
        # (data, name) -> the functions the table holds; where they were read: "rom", "list", or None (no data that
        # the ROM fills is named in build.json); and whether the kept list is there
        self.tables, self.table_address, self.table_source, self.table_listed = self._tables(compare_tables)

    # -- Segments and areas. An area is where code runs: "main" (the main program) or "overlay 4".
    def _segments(self) -> None:
        """Where build.json puts each overlay: nothing about them is written into this tool."""
        self.seg_area = {}                         # code segment -> area
        self.code = {}                             # overlay number -> (start, end) of its code
        self.data = defaultdict(list)              # overlay number -> its data segments that the ROM fills
        for s in self.build["segments"]:
            ov = s.get("overlay")
            if s.get("kind") == "code":
                self.seg_area[s["name"]] = MAIN if ov is None else f"overlay {ov}"
                if ov is not None:
                    self.code[ov] = (s["vram"], s["vram"] + s["end"] - s["start"])
            elif ov is not None and s.get("incbin") and "vram" in s:
                self.data[ov].append(s)
        for ov in self.overlays:
            if ov not in self.code:
                raise Failure(f"tools/port_filelist.py: SET_OVERLAYS names overlay {ov!r} for the set "
                              f"{self.set_name!r}, which build.json does not have (its overlays: {sorted(self.code)})")
        # all the memory an overlay fills from the ROM: from its code's start to its data's end
        self.span = {ov: (lo, max([hi] + [s["vram"] + s["end"] - s["start"] for s in self.data[ov]]))
                     for ov, (lo, hi) in self.code.items()}

    def area_of_file(self, file: str) -> str:
        """The area of a C file: that of its functions (build.json), or of the segment its folder is named after."""
        if file in self.file_area:
            return self.file_area[file]
        parts = file.split("/")
        return self.seg_area.get(parts[1], MAIN) if len(parts) > 2 else MAIN

    def together(self, a: int, b: int) -> bool:
        """Whether two overlays can be in memory at the same time: the memory they fill from the ROM does not
        overlap."""
        (alo, ahi), (blo, bhi) = self.span[a], self.span[b]
        return a != b and (ahi <= blo or bhi <= alo)

    def sees(self, area: str) -> tuple:
        """The overlays whose memory code of `area` can see, its own first. The main program sees every overlay the
        set's program has, or those that MAIN_VIEWS in tools/port_filelist.py gives a file (a view of view_of_file(),
        "main:4"); an overlay sees itself and those of the set that can be loaded beside it."""
        if area == MAIN:
            return self.overlays
        if area.startswith(MAIN + ":"):
            return tuple(int(x) for x in area[len(MAIN) + 1:].split(",") if x)
        own = int(area.split()[1])
        return (own,) + tuple(m for m in self.overlays if self.together(own, m))

    def memory_configurations(self) -> list:
        """The sets of the program's overlays that can be in memory together, each as large as it can be: for the set
        "boot" overlay 1 with 2, 1 with 3, 1 with 5, and overlay 4 alone; for the set "match" overlay 4 alone. In each,
        every address holds one overlay's code or data at most."""
        out = []
        for size in range(len(self.overlays), 0, -1):
            for combo in itertools.combinations(self.overlays, size):
                if all(self.together(a, b) for a, b in itertools.combinations(combo, 2)) \
                        and not any(set(combo) < set(c) for c in out):
                    out.append(combo)
        return sorted(out) or [()]

    def runs_in(self, file: str, overlays: tuple) -> bool:
        """Whether a C file's code runs in the memory configuration of `overlays` (memory_configurations()): a file of
        an overlay when the overlay is one of them; a file of the main program always, but one that MAIN_VIEWS in
        tools/port_filelist.py gives a view only when every overlay of its view that the set has is one of them (its
        func_8001A6AC reads overlay 4's D_801594D8, which is no variable while overlays 1 and 2 are loaded). The view is
        compared with the set's overlays, also when this object reads with one configuration's: func_8000ABC8 (view:
        overlay 1) does not run while overlay 4 is loaded."""
        area = self.area_of_file(file)
        if area != MAIN:
            return int(area.split()[1]) in overlays
        view = [ov for ov in self.choices["MAIN_VIEWS"].get(file, ()) if ov in self.set_overlays]
        return all(ov in overlays for ov in view)

    def view_of_file(self, file: str) -> str:
        """The view of memory that a C file's names are read with: its area, but for a file of the main program that
        MAIN_VIEWS names, "main:" and the overlays of the set it sees there, as tools/port_filelist.py reads it."""
        area = self.area_of_file(file)
        views = self.choices["MAIN_VIEWS"]
        if area != MAIN or file not in views:
            return area
        return f"{MAIN}:" + ",".join(str(ov) for ov in self.overlays if ov in views[file])

    def entry_call(self, file: str, name: str) -> list:
        """For a call of OVERLAY_ENTRY_CALLS in tools/port_filelist.py (a call of the loaded overlay's entry point):
        the function of each of its overlays of the set that starts at the name's address; [] for any other call."""
        ovs = self.choices["OVERLAY_ENTRY_CALLS"].get((file, name), ())
        addr = self.function_vram.get(name, self.symbols.get(name))
        return [n for ov in ovs if ov in self.overlays for n in self.at_address.get(addr, ())
                if self.function_area[n] == f"overlay {ov}"]

    def can_see(self, area: str, other: str) -> bool:
        """Whether code of `area` can use what lies in the area `other`."""
        return other == MAIN or int(other.split()[1]) in self.sees(area)

    def functions_at(self, addr: int, area: str) -> list:
        """The functions that start at addr, as code of `area` sees memory: the main program's; else its own
        overlay's; else that of each other overlay it can see."""
        by_area = defaultdict(list)
        for n in self.at_address.get(addr, ()):
            by_area[self.function_area[n]].append(n)
        if MAIN in by_area:
            return by_area[MAIN][:1]
        sees = [f"overlay {ov}" for ov in self.sees(area)]
        if not area.startswith(MAIN) and sees[0] in by_area:
            return by_area[sees[0]][:1]
        return [by_area[a][0] for a in sees if a in by_area]

    def unseen_at(self, addr: int, area: str) -> list:
        """The functions that start at addr in overlays that code of `area` cannot see."""
        return [n for n in self.at_address.get(addr, ()) if not self.can_see(area, self.function_area[n])]

    def functions_named(self, name: str, area: str) -> list:
        """The functions of build.json that a name stands for, as code of `area` sees memory: the function of that
        name, or the functions that start at the address build.json's symbols give the name. Empty for a name that
        only an overlay the area cannot see gives a meaning."""
        if name in self.function_file:
            if self.can_see(area, self.function_area[name]):
                return [name]
            return self.functions_at(self.function_vram[name], area) if self.address_name(name) else []
        return self.functions_at(self.symbols[name], area) if name in self.symbols else []

    def address_name(self, name: str) -> bool:
        """Whether a function's name only spells out its address (func_800EE640, as overlay 4's functions are named),
        so that it stands for whatever function starts there; func_800EE640_ovl1 names overlay 1's function alone."""
        m = re.fullmatch(r"func_([0-9A-F]{8})", name)
        return bool(m) and int(m.group(1), 16) == self.function_vram.get(name)

    def program_areas(self) -> set:
        """The areas of the set's program: the main program and the set's overlays."""
        return {MAIN} | {f"overlay {ov}" for ov in self.overlays}

    def definition_files(self) -> list:
        """The C files of the main program and of the set's overlays: every function the set can call is defined in
        one."""
        areas = self.program_areas()
        files = sorted({file for name, file in self.function_file.items() if self.function_area[name] in areas})
        for file in files:
            if not (self.root / file).is_file():
                raise Failure(f"{file}: not found (build.json names it)")
        return files

    def _replaced(self) -> tuple:
        """(the files of the Nintendo SDK code that the port replaces, the game files it replaces), from the table in
        docs/sdk_functions.md and the port's choices in tools/port_filelist.py, as that tool sorts them."""
        text = (self.root / "docs" / "sdk_functions.md").read_text(encoding="utf-8")
        table = text.split("\n## The functions", 1)[-1].split("\n## ", 1)[0]
        library = {m.group(1): m.group(2) for m in
                   re.finditer(r"^\|\s*[0-9A-F]{8}\s*\|\s*`([^`]+)`\s*\|[^|]*\|\s*([^|]*?)\s*\|", table, re.M)}
        if not library:
            raise Failure("docs/sdk_functions.md: its table 'The functions' was not found")
        choices = self.choices
        sdk = {self.function_file[n] for n, lib in library.items()
               if n in self.function_file and n not in choices["SDK_ROWS_THAT_ARE_GAME"]
               and lib not in choices["KEEP_SDK_LIBRARIES"] and n not in choices["KEEP_SDK_FUNCTIONS"]}
        game = {self.function_file[n] for n in choices["REPLACED_GAME_FILES"] if n in self.function_file}
        return sdk, game

    # -- The tables of function addresses.
    def table_members(self, name: str, area: str) -> list:
        """The functions whose start addresses stand in the data of `name`, when it is a table of function addresses
        in data that code of `area` can see (D_80144CF0 in overlay 4's data); [] for any other name."""
        out = []
        for data, data_area in self.table_data:
            if self.can_see(area, data_area):
                out += [n for n in self.tables.get((data, name), ()) if n not in out]
        return out

    def _data_blocks(self) -> list:
        """The blocks of data that the ROM fills, for the main program and each overlay of the set: (name, area, the
        files that hold it). The main program's is asm/data's (the sources that build.json's "assembly" names there);
        an overlay's is its raw segments of build.json (assets/ovl4_data.bin)."""
        blocks = []
        main = sorted(a["src"] for a in self.build.get("assembly", ()) if a.get("src", "").startswith("asm/data/"))
        if main:
            blocks.append((MAIN, MAIN, main))
        for ov in self.overlays:
            for s in self.data[ov]:
                blocks.append((s["name"], f"overlay {ov}", [s["incbin"]]))
        return blocks

    def _tables(self, compare: bool) -> tuple:
        """({(data, name): [the functions the table holds]}, {(data, name): the name's address}, where they were
        read, whether the kept list is there). Where they were read is "rom", "list", or None when build.json names no
        data that the ROM fills.

        Where the ROM's data has been extracted (asm/data and assets/, which build.py's first run writes), the tables
        are read from it. port/call_tables_SET.txt keeps them for a machine with no ROM: when it is there it must say the
        same, and when it is missing the summary says so (compare is False for --tables, which prints the list). Where
        the data has not been extracted, the tables are read from the list, whose names must all still be in
        build.json."""
        listing, refresh, stale = table_list(self.set_name), table_refresh(self.set_name), table_stale(self.set_name)
        blocks = self._data_blocks()
        self.table_data = [(name, area) for name, area, _ in blocks]
        if not blocks:
            return {}, {}, None, False
        missing = [f for _, _, files in blocks for f in files if not (self.root / f).is_file()]
        if missing and not compare:         # --tables, which reads only the data, stops (run says why)
            return {}, {}, "list", False
        listed, lines = self._table_list() if compare else (None, {})
        if missing and listed is None:
            raise Failure(f"{self.root / missing[0]}: not found, and {listing}, which keeps the tables of function "
                          "addresses in that data for a machine with no ROM, is missing too (build.py's first run "
                          f"extracts the data from your ROM; there, {refresh} writes the list)")
        if missing:
            if not listed:                  # emptied, as a failed "--tables > port/call_tables_SET.txt" leaves it
                raise Failure(f"{listing} names no tables, so the list is out of date. {stale}")
            ranges = {s["name"]: (s["vram"], s["vram"] + s["end"] - s["start"])
                      for ov in self.overlays for s in self.data[ov]}
            areas = dict(self.table_data)
            for (data, label), names in listed.items():
                if data not in areas:
                    raise Failure(f"{listing}:{lines[(data, label)]}: {data} is not data of the main program or "
                                  f"of the set's overlays in build.json, so the list is out of date. {stale}")
                addr = self.symbols.get(label)
                if data != MAIN and (addr is None or not ranges[data][0] <= addr < ranges[data][1]):
                    raise Failure(f"{listing}:{lines[(data, label)]}: {label} is not a label in {data} in "
                                  f"build.json, so the list is out of date. {stale}")
                for name in names:
                    if name not in self.function_file or not self.can_see(areas[data], self.function_area[name]):
                        raise Failure(f"{listing}: {name} (in {label}) is not a function of the main program or "
                                      f"of the set's overlays in build.json, so the list is out of date. "
                                      f"{stale}")
            return listed, {}, "list", True
        found, address = {}, {}
        for data, area, files in blocks:
            starts, cuts, words = self._main_data(files) if data == MAIN \
                else self._overlay_data(data, area, files[0])
            addresses = [a for a, _ in words]
            for name, addr in starts.items():
                i = bisect.bisect_right(cuts, addr)       # the next label after the name ends its data
                stop = cuts[i] if i < len(cuts) else 1 << 32
                inside = words[bisect.bisect_left(addresses, addr):bisect.bisect_left(addresses, stop)]
                names = sorted({n for _, value in inside for n in self.functions_at(value, area)})
                if names:
                    found[(data, name)] = names
                    address[(data, name)] = addr
        if listed is not None and found != listed:
            diff = []
            for key in sorted(set(found) | set(listed), key=lambda k: (k[0], address.get(k, 0), k[1])):
                have, said = set(found.get(key, ())), set(listed.get(key, ()))
                label = f"{key[1]} ({key[0]})"
                if key not in found:
                    diff.append(f"    {label}: the list names it, but its data holds no function's address")
                elif key not in listed:
                    diff.append(f"    {label}: holds {plural(len(have), 'function')}, but the list does not name it")
                else:
                    diff += [f"    {label}: holds {n}, which the list does not name" for n in sorted(have - said)]
                    diff += [f"    {label}: the list names {n}, which it does not hold" for n in sorted(said - have)]
            raise Failure(f"{listing} is out of date: the ROM's data says otherwise:\n" + "\n".join(diff[:20])
                          + ("\n    ..." if len(diff) > 20 else "")
                          + f"\nWrite it again with {refresh}, in {self.root}, and commit it with the change")
        return found, address, "rom", listed is not None

    def _main_data(self, files: list) -> tuple:
        """The main program's data, from asm/data: ({name: address}, the labels' addresses in order, [(address,
        value)] for its .word entries that are an address). The names are asm/data's labels and the build.json
        symbols that lie among the words (the C names a place inside a label's block that way); only a label ends the
        data of the name before it. A word of the overlay table (OVERLAY_TABLE_LABELS) that is an address in the
        overlays' range is left out: it is a load address, not a function to call."""
        starts, words = {}, []
        skip = self.choices["OVERLAY_TABLE_LABELS"]
        overlay_lo = min([lo for lo, _ in self.span.values()] + [1 << 32])
        for file in files:
            label = None
            for line in (self.root / file).read_text(encoding="utf-8", errors="replace").splitlines():
                m = _ASM_LABEL.match(line)
                if m:
                    label = m.group(1)
                    continue
                if _ASM_END.match(line):
                    label = None
                    continue
                m = _ASM_ADDRESS.match(line)       # "/* ROM VRAM WORD */ .word ..." in data, "/* VRAM */" in BSS
                if m is None or label is None:
                    continue
                addr = int(m.group(2) or m.group(1), 16)
                starts.setdefault(label, addr)
                w = _ASM_WORD.search(line)
                for n, item in enumerate(w.group(1).split(",") if w else ()):
                    item = item.strip()
                    value = self.function_vram.get(item, self.symbols.get(item))
                    if value is None and re.fullmatch(r"0x[0-9A-Fa-f]{1,8}", item):
                        value = int(item, 16)
                    if value is not None and not (label in skip and value >= overlay_lo):
                        words.append((addr + 4 * n, value))
        cuts = sorted(set(starts.values()))
        words.sort()
        for name, addr in self.symbols.items():
            if words and words[0][0] <= addr <= words[-1][0] and name not in self.function_file:
                starts.setdefault(name, addr)
        return starts, cuts, words

    def _overlay_data(self, data: str, area: str, incbin: str) -> tuple:
        """One block of an overlay's data from the ROM: ({label: address}, the labels' addresses in order, [(address,
        word)] for every 32-bit word).
        Its labels are the build.json symbols inside it. Data names carry no overlay's mark, and other overlays have
        code, data or BSS at the same addresses, so three kinds of symbol are another overlay's and not a label here:
        one that C files use, none of which can see this overlay; one that no C file uses, at an address where a
        function of an overlay that this one cannot see starts; and a name func_... where such a function starts,
        whoever uses it (func_80144FE0, another name of overlay 3's function, lies inside a table of overlay 4's
        data). tools/port_filelist.py sorts them the same way."""
        s = next(s for ov in self.overlays for s in self.data[ov] if s["name"] == data)
        blob = (self.root / incbin).read_bytes()
        if len(blob) != s["end"] - s["start"]:
            raise Failure(f"{incbin}: {len(blob)} bytes, but build.json gives the segment {data} "
                          f"{s['end'] - s['start']}")
        base, end = s["vram"], s["vram"] + len(blob)
        inside = {n: a for n, a in self.symbols.items()
                  if base <= a < end and n not in self.function_file and n not in self.choices["NOT_LABELS"]}
        users = self._users(set(inside))
        mine = {MAIN, area} | {f"overlay {ov}" for ov in self.sees(area)}
        starts = {n: a for n, a in inside.items()
                  if (users.get(n, set()) & mine or not (users.get(n) or self.unseen_at(a, area)))
                  and not (n.startswith("func_") and self.unseen_at(a, area))}
        words = [(base + off, struct.unpack_from(">I", blob, off)[0]) for off in range(0, len(blob) - 3, 4)]
        return starts, sorted(set(starts.values())), words

    def _users(self, names: set) -> dict:
        """For each of `names`, the areas whose C files hold it in their text (comments left out)."""
        if not hasattr(self, "_identifiers"):
            self._identifiers = []                  # (area, the identifiers in the file's text), read once
            for file in sorted(set(self.function_file.values())):
                path = self.root / file
                if path.is_file():
                    text = _COMMENT.sub(" ", path.read_text(encoding="utf-8", errors="replace"))
                    self._identifiers.append((self.file_area[file], set(_IDENTIFIER.findall(text))))
        users = defaultdict(set)
        for area, identifiers in self._identifiers:
            for name in identifiers & names:
                users[name].add(area)
        return users

    def _table_list(self) -> tuple:
        """port/call_tables_SET.txt as ({(data, table): [functions]}, {(data, table): its first line}), or (None, {})
        when it is missing."""
        listing = table_list(self.set_name)
        path = self.root / listing
        if not path.is_file():
            return None, {}
        tables, lines = defaultdict(set), {}
        for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
            s = line.strip()
            if not s or s.startswith("#"):
                continue
            fields = s.split()
            if len(fields) != 3:
                raise Failure(f"{listing}:{n}: expected the data, a table and a function, separated by tabs")
            tables[(fields[0], fields[1])].add(fields[2])
            lines.setdefault((fields[0], fields[1]), n)
        return {key: sorted(names) for key, names in tables.items()}, lines

    def table_list_text(self) -> str:
        """port/call_tables_SET.txt as --tables prints it: a comment, then one table and one function per line."""
        out = [f"# The tables of function addresses in the data that the ROM fills, as the set {self.set_name}'s program",
               "# sees them, and the functions each holds: the data (\"" + MAIN + "\" for the main program's, or an",
               "# overlay's data segment of build.json), the table and one function per line, separated by tabs.",
               "# tools/port_calls.py reads the tables from the ROM's data where build.py has extracted it, and stops",
               "# when this list says otherwise; on a machine with no ROM (CI, releases) it reads this list. It holds",
               "# only names of the decompilation's labels and functions.",
               f"# Written by {table_refresh(self.set_name)}"]
        order = [name for name, _ in self.table_data]
        for key in sorted(self.tables, key=lambda k: (order.index(k[0]), self.table_address[k], k[1])):
            out += [f"{key[0]}\t{key[1]}\t{name}" for name in self.tables[key]]
        return "\n".join(out) + "\n"


def port_choices(root: Path) -> dict:
    """The port's choices, which tools/port_filelist.py keeps at its top, read from its text with Python's own
    parser, so that they stay in one place: the code the port replaces (REPLACED_GAME_FILES, KEEP_SDK_LIBRARIES,
    KEEP_SDK_FUNCTIONS, SDK_ROWS_THAT_ARE_GAME), the overlays each set's program has (SET_OVERLAYS), the labels of
    the overlay table (OVERLAY_TABLE_LABELS), the symbols in an overlay's data that are no labels (NOT_LABELS), the
    views of files of the main program (MAIN_VIEWS), the calls of the loaded overlay's entry points
    (OVERLAY_ENTRY_CALLS) and the functions of absent overlays that the port stands in for (STAND_INS). (The tool is
    not imported: that would write a __pycache__ folder into tools/.)"""
    script = root / "tools" / "port_filelist.py"
    if not script.is_file():
        raise Failure(f"{script} not found: it holds the port's choices of the code it replaces")
    wanted = ("REPLACED_GAME_FILES", "KEEP_SDK_LIBRARIES", "KEEP_SDK_FUNCTIONS", "SDK_ROWS_THAT_ARE_GAME",
              "SET_OVERLAYS", "OVERLAY_TABLE_LABELS", "NOT_LABELS", "MAIN_VIEWS", "OVERLAY_ENTRY_CALLS", "STAND_INS")
    found = {}
    for node in ast.parse(script.read_text(encoding="utf-8")).body:
        names = [t.id for t in getattr(node, "targets", ()) if isinstance(t, ast.Name)]
        if isinstance(node, ast.Assign) and names and names[0] in wanted:
            value = node.value
            if isinstance(value, ast.Call) and getattr(value.func, "id", "") == "frozenset":
                value = value.args[0] if value.args else ast.Tuple(elts=[], ctx=ast.Load())   # frozenset({...})
            try:
                value = ast.literal_eval(value)
                found[names[0]] = {k: tuple(v) for k, v in value.items()} \
                    if names[0] in ("SET_OVERLAYS", "MAIN_VIEWS", "OVERLAY_ENTRY_CALLS", "STAND_INS") else set(value)
            except (ValueError, TypeError, AttributeError):
                raise Failure(f"{script}: {names[0]} is not a plain table of names") from None
    missing = [w for w in wanted if w not in found]
    if missing:
        raise Failure(f"{script}: {', '.join(missing)} not found")
    return found


def same_flags(root: Path) -> None:
    """Stops when tools/port_check.py, which compiles the files with the port's flags, has other PC_FLAGS than this
    tool: the two must read the same code. (A decompilation without that tool, such as a test's stand-in, is not
    checked.)"""
    script = root / "tools" / "port_check.py"
    if not script.is_file():
        return
    for node in ast.parse(script.read_text(encoding="utf-8")).body:
        names = [t.id for t in getattr(node, "targets", ()) if isinstance(t, ast.Name)]
        if isinstance(node, ast.Assign) and names == ["PC_FLAGS"]:
            try:
                theirs = list(ast.literal_eval(node.value))
            except ValueError:
                raise Failure(f"{script}: PC_FLAGS is not a plain list, so this tool cannot compare it with its own") \
                    from None
            if theirs != PC_FLAGS:
                raise Failure("PC_FLAGS of tools/port_calls.py and of tools/port_check.py differ, so the two tools "
                              "would read different code: " + " ".join(sorted(set(theirs) ^ set(PC_FLAGS)))
                              + " (or their order). Both must equal the flags the port gives game files")
            return
    raise Failure(f"{script}: PC_FLAGS not found, so this tool cannot compare it with its own")


def pc_renames(root: Path) -> dict:
    """The functions that include/port.h renames for the PC (#define bcopy port_bcopy), as {N64 name: PC name}: a
    call's partner in the N64 view has the N64 name."""
    header = root / "include" / "port.h"
    if not header.is_file():
        return {}
    return {m.group(1): m.group(2) for m in
            re.finditer(r"^#define\s+(\w+)\s+((?:port|n64)_\w+)\s*$", header.read_text(encoding="utf-8"), re.M)}


# The error lines that tools/port_filelist.py printed for a set whose list it gave with exit status 1 (set name ->
# lines): read_file_set() accepts that for a set other than "match", and the tools report what follows from it as
# findings instead of stopping.
LIST_ERRORS: dict = {}


def read_file_set(root: Path, files_from: Path | None, set_name: str = "match") -> list:
    """The program's files, as paths from the decompilation's folder (src/main/x.c). For the set "match" the list must
    be complete (tools/port_filelist.py's exit status 0). For another set, exit status 1 is accepted too: the list is
    the whole program then, but some of its names wait for a later step (in the set "boot", the names that two
    overlays both use, for one). A note on standard error says how many errors tools/port_filelist.py gave, and
    LIST_ERRORS keeps them."""
    if files_from is not None:
        if not files_from.is_file():
            raise Failure(f"{files_from}: no such file")
        lines, source = files_from.read_text(encoding="utf-8").splitlines(), str(files_from)
    else:
        script = root / "tools" / "port_filelist.py"
        if not script.is_file():
            raise Failure("tools/port_filelist.py not found: give the file set with --files-from")
        proc = subprocess.run([sys.executable, "-B", str(script), "--set", set_name], cwd=root, capture_output=True,
                              text=True)
        if proc.returncode == 1 and set_name != "match":
            LIST_ERRORS[set_name] = [x for x in proc.stderr.splitlines() if re.match(r"(error: |\S+:\d+: error: )", x)]
            print(f"note: tools/port_filelist.py --set {set_name} gave its list with exit status 1 and "
                  f"{plural(len(LIST_ERRORS[set_name]), 'error')} (names that wait for a later step); the list is used "
                  "as it is", file=sys.stderr)
        elif proc.returncode != 0:
            raise Failure(f"tools/port_filelist.py --set {set_name} failed (exit {proc.returncode}):\n{proc.stderr}")
        lines, source = proc.stdout.splitlines(), "tools/port_filelist.py"
    files = []
    for line in lines:
        s = line.strip()
        if s and not s.startswith("#"):
            rel = s if s.startswith("src/") else f"src/{s}"
            if not (root / rel).is_file():
                raise Failure(f"{source}: {s}: no such file in {root / 'src'}")
            files.append(rel)
    if not files:
        raise Failure(f"{source}: the file set is empty")
    return sorted(set(files))


class Definitions:
    """Finds the definition a call reaches, the way the N64 link does, as the calling file sees memory."""

    def __init__(self, facts: list, decomp: Decomp, file_set: set):
        self.decomp = decomp
        self.in_file = defaultdict(dict)                   # file -> name -> definition
        self.global_defs = defaultdict(list)                # name -> the definitions that are not static
        for f in facts:
            for d in f["definitions"]:
                self.in_file[d["file"]][d["name"]] = d
                if not d["static"]:
                    self.global_defs[d["name"]].append(d)
        for ds in self.global_defs.values():                 # two global definitions: the one in the set wins
            ds.sort(key=lambda d: (d["file"] not in file_set, d["file"]))
        self.ambiguous = {n: [d["file"] for d in ds] for n, ds in self.global_defs.items() if len(ds) > 1}
        self.float_externs = {}                             # extern variables a file of the set declares as a float
        for f in sorted(facts, key=lambda f: f["file"]):
            for v in f["externs"] if f["file"] in file_set else ():
                if v["view"].replace("[]", "") in ("f32", "f64"):
                    self.float_externs.setdefault(v["name"], f"{f['file']}:{v['line']}")

    def visible(self, name: str, area: str) -> dict | None:
        """The global definition of `name` that code of `area` can use, if any."""
        return next((d for d in self.global_defs.get(name, ())
                     if self.decomp.can_see(area, self.decomp.area_of_file(d["file"]))), None)

    def resolve(self, name: str, file: str) -> tuple:
        """What a name used in `file` reaches: ([(definition, how it was found)], the file of a function that has no
        C definition for the PC or None, why only an overlay outside the program can satisfy the name or None).
        Mostly one definition; a name at an address where several overlays of the set have a function reaches each."""
        dec, area = self.decomp, self.decomp.view_of_file(file)
        own = self.in_file[file].get(name)
        if own is not None:
            return self._aliases([(own, "name")]), None, None
        found, no_definition, outside = [], None, None
        entries = dec.entry_call(file, name)
        if entries:
            # a call of the loaded overlay's entry point: the function of each overlay that can be loaded there
            for other in entries:
                od = self.visible(other, area)
                if od is not None:
                    found.append((od, "name" if other == name else
                                  f"{other} can be loaded at {name}'s address (OVERLAY_ENTRY_CALLS)"))
                else:
                    no_definition = dec.function_file[other]
            return self._aliases(found), no_definition, None
        d = self.visible(name, area)
        if d is not None:
            found.append((d, "name"))
            if name in dec.function_vram and dec.area_of_file(d["file"]) != area:
                # An overlay's function called from outside that overlay by its address name: the name stands for
                # whatever is loaded at the address, so in a set with more overlays, for each one's function there.
                for other in dec.functions_at(dec.function_vram[name], area):
                    od = self.visible(other, area)
                    if other != name and od is not None:
                        found.append((od, f"{other} can be loaded at {name}'s address"))
        elif name in dec.function_file:
            where = dec.function_area[name]
            if dec.can_see(area, where):
                no_definition = dec.function_file[name]         # a function its file does not define in C for the PC
            elif dec.address_name(name) and dec.functions_at(dec.function_vram[name], area):
                # Overlay 4's functions are named by their address alone, so the name stands for whatever function
                # starts there in the overlays this file can see (func_800D9960 is overlay 1's func_800D9960_ovl1 in
                # a program with overlay 1 and without overlay 4).
                for other in dec.functions_at(dec.function_vram[name], area):
                    od = self.visible(other, area)
                    if od is not None:
                        found.append((od, f"{name} is the address of {other}, which is what {file} sees there"))
                    else:
                        no_definition = dec.function_file[other]
            else:
                outside = (f"{name} is a function of {where} ({dec.function_file[name]}), "
                           + ("which this program does not have" if int(where.split()[1]) not in dec.overlays
                              else f"which is never in memory together with {area}"))
        elif name in dec.symbols:
            addr = dec.symbols[name]
            for other in dec.functions_at(addr, area):
                od = self.visible(other, area)
                if od is not None:
                    found.append((od, f"build.json puts {name} at {other}'s address"))
                else:
                    no_definition = dec.function_file[other]
            unseen = dec.unseen_at(addr, area)
            if not found and no_definition is None and unseen:
                outside = (f"{name} is 0x{addr:08X}, where only " + " and ".join(
                    f"{n} of {dec.function_area[n]}" for n in unseen) + f" start{'s' * (len(unseen) == 1)}: "
                    + ("an overlay" if len(unseen) == 1 else "overlays") + f" that {file} cannot see")
        return self._aliases(found), no_definition, outside

    def function(self, name: str) -> tuple:
        """([(definition, "name")], the file when it has no C definition for the PC) for a function of build.json
        named exactly, as a table of function addresses names it."""
        ds = self.global_defs.get(name)
        if ds:
            return self._aliases([(ds[0], "name")]), None
        return [], self.decomp.function_file.get(name)

    def _aliases(self, found: list) -> list:
        """Follows __attribute__((alias("other"))), which names a function of the same file."""
        out = []
        for d, how in found:
            for _ in range(4):
                if d is None or not d["alias"]:
                    break
                d, how = self.in_file[d["file"]].get(d["alias"]), f"{d['name']} is an alias of {d['alias']}"
            if d is not None:
                out.append((d, how))
        return out


# ---------------------------------------------------------------------------------------------------------------------
# The reports.
# ---------------------------------------------------------------------------------------------------------------------
def signature(ret: str, name: str, params: list | None) -> str:
    """A function's declaration as C writes it: 'void f(s32 a)', 'void f(void)', or 'void f()' with no prototype."""
    inside = "" if params is None else ", ".join(params) or "void"
    return declaration(ret, name) + f"({inside})"


def build_rows(facts: list, defs: Definitions, file_set: set, report: set, stats: Counter, notes: dict) -> list:
    """One row for each flagged call made in the report's files, and one for each function's name that such a file
    declares as a variable (class N). Stops (Failure) when a call reaches a function that lies outside the set and that
    the port does not replace, or one that only an overlay outside the program can satisfy: the set is then
    incomplete, or the file is wrong. notes collects, for the summary: the calls through each table ("tables") and the
    main program's calls into an overlay ("crossings")."""
    dec = defs.decomp
    rows, outside, elsewhere, unknown = [], [], [], []
    replaced = dec.sdk_files | dec.replaced_files
    for f in facts:
        if f["file"] not in report:
            continue
        area = dec.view_of_file(f["file"])
        for c in f["calls"]:
            row = {"location": f"{f['file']}:{c['line']}", "file": f["file"], "line": c["line"], "caller": c["caller"],
                   "call": c["text"]}
            stats["calls"] += 1
            table = None
            if c["how"] == "indirect":
                stats["through a function pointer"] += 1
                if c["table"]:
                    rows.append(dict(row, callee=f"indirect:{c['base']}", cls="G", effect=CRASH, view=c["view"],
                                     reason=f"the call {c['table']}: a PC function pointer is 8 bytes"))
                # a call through a table of function addresses reaches each function the table holds
                members = dec.table_members(c["base"] or "", area)
                if members:
                    table = c["base"]
                    notes["tables"][table].append(row["location"])
                    stats["through a table"] += 1
                    stats["functions reached through a table"] += len(members)
                reached = [(name,) + defs.function(name) for name in members]
            else:
                found, no_definition, why = defs.resolve(c["callee"], f["file"])
                if why and c["callee"] in dec.choices["STAND_INS"].get(dec.set_name, ()):
                    # a function of an overlay the program does not have, which the port gives a stand-in
                    # (tools/port_filelist.py, STAND_INS): no call to rate
                    stats["to the port's stand-ins (STAND_INS)"] += 1
                    continue
                if why:
                    elsewhere.append(f"{row['location']}: {why}")
                    continue
                reached = [(c["callee"], found, no_definition)]
            for callee, found, no_definition in reached:
                if not found:
                    if no_definition is not None and no_definition not in file_set and no_definition not in replaced:
                        outside.append(f"{row['location']}: {callee} is defined in {no_definition}")
                    elif no_definition is None and callee not in dec.port_names \
                            and not callee.startswith("__builtin_"):
                        where = (f"build.json puts it at 0x{dec.symbols[callee]:08X}, where no function of the "
                                 "program starts" if callee in dec.symbols else "nothing defines it")
                        unknown.append(f"{row['location']}: {callee}: {where}")
                    else:
                        stats[f"no C definition: {callee}"] += 1
                    continue
                if table is None:
                    stats["reach a C definition"] += 1
                for d, how in found:
                    if d["file"] not in file_set and d["file"] not in replaced:
                        outside.append(f"{row['location']}: {callee} is defined in {d['file']}")
                        continue
                    new = rate_call(c, d, how, callee, table, file_set, defs)
                    if area.startswith(MAIN) and table is None and dec.area_of_file(d["file"]) != MAIN:
                        notes["crossings"].append((row["location"], callee, d["name"], d["file"],
                                                   f"{new['cls']}, {new['effect']}" if new else "not flagged"))
                    if new is not None:
                        rows.append(dict(row, **new))
        rows += data_rows(f, defs)
    problems = []
    if unknown:
        problems.append(f"{plural(len(unknown), 'call')} {'name' if len(unknown) != 1 else 'names'} no function: no "
                        "C file of the main program or of its overlays defines the name, build.json has no function "
                        "of the program there, and neither include/port.h nor include/port_decls.h declares it (only "
                        "those names and the compiler's __builtin_ functions may lack a C definition):\n"
                        + "\n".join(f"    {x}" for x in unknown[:20]) + ("\n    ..." if len(unknown) > 20 else ""))
    if elsewhere:
        problems.append(f"{plural(len(elsewhere), 'call')} can be satisfied only by an overlay that the program does "
                        f"not have (its overlays: SET_OVERLAYS[{dec.set_name!r}] at the top of "
                        "tools/port_filelist.py), so the file set is incomplete or the file is wrong:\n"
                        + "\n".join(f"    {x}" for x in elsewhere[:20]) + ("\n    ..." if len(elsewhere) > 20 else ""))
    if outside:
        problems.append(f"the file set is incomplete: {plural(len(outside), 'call')} "
                        f"{'reach' if len(outside) != 1 else 'reaches'} functions outside it that "
                        "the port does not replace (the port's choices at the top of tools/port_filelist.py name what "
                        "it replaces):\n" + "\n".join(f"    {x}" for x in outside[:20])
                        + ("\n    ..." if len(outside) > 20 else ""))
    if problems and LIST_ERRORS.get(dec.set_name):
        # tools/port_filelist.py gave this set's list with errors: what they leave unresolved is a finding of the
        # measurement here, not a reason to stop (the summary prints it, and the exit status is 1)
        notes["problems"] = problems
    elif problems:
        raise Failure("\n".join(problems))
    rows.sort(key=lambda r: (r["file"], r["line"], r["callee"]))
    return rows


def data_rows(f: dict, defs: Definitions) -> list:
    """The class N rows of one file: each extern variable it declares (or uses through a header's declaration) whose
    name is a function of the program as the file sees memory. The file then reads or writes the function's code as
    data: a wrong value when it uses the name, harmless when it only declares it."""
    dec, file = defs.decomp, f["file"]
    area = dec.view_of_file(file)
    declared = [(v["name"], v["type"], v["line"], "") for v in f["externs"]]
    declared += [(name, t, f["uses"][name][0][0], " (declared in a header)")
                 for name, t in sorted(f.get("header_externs", {}).items()) if f["uses"].get(name)]
    rows = []
    for name, vtype, line, where_declared in declared:
        functions = dec.functions_named(name, area)
        d = defs.visible(functions[0] if functions else name, area)
        if not functions and d is None:
            continue
        function = functions[0] if functions else d["name"]
        where = dec.function_file.get(function) or d["file"]
        whose = dec.function_area.get(function, MAIN)
        whose = "the main program" if whose == MAIN else whose
        uses = f["uses"].get(name, [])
        lines = ", ".join(str(n) for n in sorted({n for n, _ in uses})[:8])
        other = "" if function == name else f" (build.json puts {name} at {function}'s address)"
        reason = (f"{file} declares {name} as a variable ({vtype}){where_declared}, but in this program the name is "
                  f"the function {function} of {whose} ({where}){other}")
        if uses:
            n64 = "the function's N64 instructions" if whose == "the main program" else \
                "whatever is loaded at that address: another overlay's data or code while that overlay is in memory"
            reason += (f"; the file uses it at line{'s' * (len({n for n, _ in uses}) != 1)} {lines}, so on the PC it "
                       f"reads or writes the bytes of compiled code, where the N64 reads {n64}")
        else:
            reason += "; the file never uses it"
        rows.append({"location": f"{file}:{line}", "file": file, "line": line,
                     "caller": next((caller for _, caller in uses if caller), ""), "call": "",
                     "callee": name, "cls": "N", "effect": WRONG if uses else HARMLESS,
                     "view": "extern " + variable_declaration(vtype, name),
                     "definition": signature(d["ret"], d["name"], [declaration(t, n) for t, _, n in d["params"]])
                     if d else "", "defined_at": f"{d['file']}:{d['line']}" if d else where, "reason": reason})
    return rows


def variable_declaration(t: str, name: str) -> str:
    """'u8[]' and 'x' as 'u8 x[]'; other types as declaration() writes them."""
    m = re.match(r"^(.*?)\s*((?:\[[^\]]*\])+)$", t)
    return declaration(m.group(1), name) + m.group(2) if m else declaration(t, name)


def rate_call(c: dict, d: dict, how: str, callee: str, table: str | None, file_set: set, defs: Definitions) -> dict:
    """The row of one call to the definition d (callee: the name it is called by; table: the table of function
    addresses the call goes through, if any), or None when the call is not flagged."""
    findings = call_findings(c, d, defs.float_externs)
    if not findings:
        return None
    worst = max(findings, key=lambda x: SEVERITY[x[1]])
    effect = worst[1]
    notes = [how] if how != "name" else []
    if table:
        notes.append(f"a call through the table {table}, which holds the address of {d['name']}, as {c['view']}")
    elif c["how"] == "cast":
        notes.append(f"called through a cast to {c['view']}")
    if d["knr"]:
        notes.append("an old-style definition, which receives its arguments promoted")
    if d["file"] not in file_set and effect != NOT_RATED:
        own = [x for x in findings if caller_side(x, d) and x[1] in BLOCKING]
        if d["file"] in defs.decomp.sdk_files and own:
            worst = max(own, key=lambda x: SEVERITY[x[1]])
            effect = worst[1]
            notes.append(f"the port replaces {d['file']}, Nintendo SDK code, with a stand-in; the {worst[0]} finding "
                         "is on the caller's side, so it holds whatever types the stand-in takes")
        else:
            effect = SDK if d["file"] in defs.decomp.sdk_files else REPLACED
            notes.append(f"the port replaces {d['file']}; as compiled it would be {worst[1]}")
    ret, plist = split_function_type(c["view"])
    return {"callee": d["name"] if table else callee, "cls": worst[0], "effect": effect,
            "view": signature(ret, d["name"] if table else callee, split_parameters(plist)) if c["view"] else "",
            "definition": signature(d["ret"], d["name"], [declaration(t, n) for t, _, n in d["params"]]),
            "defined_at": f"{d['file']}:{d['line']}",
            "reason": "; ".join(x[2] for x in findings) + (f" ({'; '.join(notes)})" if notes else "")}




EXTERN_KINDS = {
    "pointer and integer views": "crash: a 64-bit pointer read or written through a 32-bit view",
    "struct and other views": "layout: the offsets move if the struct holds a pointer",
    "different struct views": "layout: the offsets move if a struct holds a pointer",
    "different widths": "byte order: a narrower view reads other bytes on a little-endian PC",
    "same width": "harmless: signedness, f32 and s32 views of the same bits, array or scalar",
}


def extern_rows(facts: list, file_set: set) -> tuple:
    """The extern variables that the set's files declare with more than one type; and how many they declare."""
    seen = defaultdict(list)
    for f in facts:
        if f["file"] in file_set:
            for v in f["externs"]:
                seen[v["name"]].append((f"{f['file']}:{v['line']}", v["view"]))
    rows = []
    for name, decls in seen.items():
        views = Counter(view for _, view in decls)
        if len(views) < 2:
            continue
        widths = {width_class(view) for view in views}
        if "pointer" in widths and len(widths) > 1:
            kind = "pointer and integer views"
        elif "struct" in widths:
            kind = "struct and other views" if len(widths) > 1 else "different struct views"
        else:
            kind = "different widths" if len(widths) > 1 else "same width"
        example = {}
        for where, view in decls:
            example.setdefault(view, where)
        rows.append({"symbol": name, "kind": kind, "effect": EXTERN_KINDS[kind],
                     "files": len({where.rsplit(":", 1)[0] for where, _ in decls}),
                     "views": "; ".join(f"{v} x{n} (e.g. {example[v]})" for v, n in views.most_common())})
    rows.sort(key=lambda r: (list(EXTERN_KINDS).index(r["kind"]), -r["files"], r["symbol"]))
    return rows, len(seen)


def width_class(view: str) -> str:
    """What decides whether two views of a variable agree on the PC: pointer, struct, or the element's width."""
    v = view.replace("[]", "")
    if v.endswith("*") or v.startswith("fnptr/"):
        return "pointer"
    if v.startswith("struct:"):
        return "struct"
    return {"s8": "1", "u8": "1", "s16": "2", "u16": "2", "s32": "4", "u32": "4", "f32": "4", "s64": "8", "u64": "8",
            "f64": "8"}.get(v, v)


def read_allow(path: Path) -> dict:
    """The allow file: one row per line, FILE:LINE, the callee, the class and the reason, separated by tabs; # starts
    a comment line. An entry allows only a row of its class, so that a new finding of another class at the same call
    is not allowed by mistake. Returns (location, callee, class) -> (line number in the allow file, reason)."""
    if not path.is_file():
        raise Failure(f"{path}: no such allow file")
    allow = {}
    for n, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        if not line.strip() or line.startswith("#"):
            continue
        parts = [p.strip() for p in line.split("\t", 3)]
        if len(parts) != 4 or not parts[3] or not re.match(r"\S+:\d+$", parts[0]) or parts[2] not in CLASSES:
            raise Failure(f"{path}:{n}: expected FILE:LINE, the callee, the class (A1, D, ...) and a reason, "
                          "separated by tabs")
        loc = parts[0] if parts[0].startswith("src/") else f"src/{parts[0]}"
        allow[(loc, parts[1], parts[2])] = (n, parts[3])
    return allow


def ignored_by_git(root: Path, path: Path) -> bool:
    """Whether git ignores a path inside the decompilation (notes/ is ignored), so that writing there changes nothing
    git sees; False where git cannot tell."""
    try:
        proc = subprocess.run(["git", "check-ignore", "-q", str(path)], cwd=root, capture_output=True)
    except OSError:
        return False
    return proc.returncode == 0


def write_tsv(path: Path, columns: list, rows: list) -> None:
    with open(path, "w", encoding="utf-8", newline="\n") as out:
        out.write("\t".join(title for title, _ in columns) + "\n")
        for r in rows:
            out.write("\t".join(str(r.get(key, "")).replace("\t", " ") for _, key in columns) + "\n")


def summary_table(rows: list) -> list:
    """Flagged calls by class (rows) and effect (columns)."""
    table = Counter((r["cls"], r["effect"]) for r in rows)
    width = max(len(f"{k} {v}") for k, v in CLASSES.items()) + 1
    lines = ["  " + "class".ljust(width) + "".join(e.rjust(len(e) + 1) for e in EFFECTS) + " total"]
    for cls, words in CLASSES.items():
        counts = [table[(cls, e)] for e in EFFECTS]
        if sum(counts):
            lines.append("  " + f"{cls} {words}".ljust(width)
                         + "".join(str(n or "").rjust(len(e) + 1) for n, e in zip(counts, EFFECTS))
                         + str(sum(counts)).rjust(6))
    return lines


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 epilog="Exit status: 0 no call is rated crash or wrong value, apart from those the "
                                        "allow file lists; 1 one is; 2 the tool cannot run. The effects, the classes "
                                        "and how the tool works: see the comment at the top of tools/port_calls.py "
                                        "and docs/port.md.")
    ap.add_argument("--decomp", type=Path, default=Path(__file__).resolve().parent.parent,
                    help="the decompilation's folder (default: %(default)s)")
    ap.add_argument("--set", default="match", metavar="NAME",
                    help="the program: its files come from tools/port_filelist.py --set NAME (unless --files-from "
                         "gives them), and its overlays from SET_OVERLAYS there (default: %(default)s)")
    ap.add_argument("--files-from", type=Path, metavar="LIST",
                    help="read the file set from LIST, one path per line, instead of from tools/port_filelist.py")
    ap.add_argument("--only", nargs="+", default=[], metavar="FILE", help="report only the calls made in these files")
    ap.add_argument("--allow", type=Path, metavar="FILE",
                    help="rows rated crash or wrong value that wait for a later step: FILE:LINE, callee, class, "
                         "reason")
    ap.add_argument("--tsv", type=Path, metavar="FILE", help="write every flagged call to FILE")
    ap.add_argument("--externs", type=Path, metavar="FILE",
                    help="write the extern variables declared with more than one type to FILE")
    ap.add_argument("--quiet", action="store_true", help="print the summary only, not each blocking call")
    ap.add_argument("--clang", default="clang", help="the clang to run (default: %(default)s)")
    ap.add_argument("--jobs", type=int, default=os.cpu_count() or 1,
                    help="clang processes at a time (default: the number of CPU threads, %(default)s here)")
    ap.add_argument("--tables", action="store_true",
                    help=f"print the tables of function addresses in the data that the ROM fills (the main "
                         f"program's and that of the set's overlays) and the functions each holds, as "
                         f"{table_list('SET')} keeps them, and check no calls (needs the ROM's data, not clang)")
    ap.add_argument("--self-test", action="store_true",
                    help="the controls of the lookup of names in the set boot (several overlays); needs no clang")
    a = ap.parse_args()
    try:
        return self_test(a.decomp.resolve()) if a.self_test else run(a)
    except Failure as e:
        print(f"port_calls: error: {e}", file=sys.stderr)
    except KeyboardInterrupt:
        print("port_calls: stopped before it finished", file=sys.stderr)
    except Exception:  # a fault in this tool: exit status 2, not the 1 of a blocking call
        traceback.print_exc()
        print("port_calls: error: the error above is a fault in tools/port_calls.py itself, or an input it cannot "
              "read", file=sys.stderr)
    return 2


# The controls of --self-test, on the set "boot": (the calling file, the name it calls, what MAIN_VIEWS or
# OVERLAY_ENTRY_CALLS give the file for the control (None: the file taken out), the functions the call must reach).
# Each first runs with the port's choices as they are, and must reach the functions of its fourth column then too, or
# fewer; with the change, it must reach exactly those of the last column.
# - The main program's func_8001BDDC runs in the match (MAIN_VIEWS: overlay 4). Taken out of MAIN_VIEWS, its call of
#   func_800EE640 reaches overlay 1's func_800EE640_ovl1 too, which is never loaded while it runs.
# - The main program's func_8000ABC8 sets up overlay 1 (MAIN_VIEWS: overlay 1). Given overlay 4's view instead, its call
#   of func_800E74B8 (overlay 1's func_800E74B8_ovl1) reaches nothing: an overlay it cannot see.
# - func_800007AC calls the loaded overlay's entry (OVERLAY_ENTRY_CALLS: overlays 1 and 4): it reaches both entries.
#   Given overlay 4 alone, it reaches overlay 4's alone: the lookup takes the overlays from OVERLAY_ENTRY_CALLS. (Taken
#   out, the call reaches both all the same, because the name's address is where each of them starts; the table
#   only names the overlays and says why.)
SELF_TEST_CALLS = [
    ("src/main/func_8001BDDC.c", "func_800EE640", None, ["func_800EE640"], ["func_800EE640", "func_800EE640_ovl1"]),
    ("src/main/func_8000ABC8.c", "func_800E74B8", (4,), ["func_800E74B8_ovl1"], []),
    ("src/main/func_800007AC.c", "func_800D9960", (4,), ["func_800D9960", "func_800D9960_ovl1"], ["func_800D9960"]),
]


def self_test(root: Path) -> int:
    """The controls of Definitions.resolve() in the set "boot", on definitions made up from build.json's functions
    (every function defined in its own C file, as build.json puts it): what a call reaches with the port's choices,
    and with one of them changed. Needs no clang. Exit status 0 when every control behaves as expected, else 1."""
    dec = Decomp(root, "boot", False)
    facts = [{"file": f, "externs": [], "definitions": [{"file": f, "name": n, "static": False, "alias": None}]}
             for n, f in sorted(dec.function_file.items())]
    defs = Definitions(facts, dec, {f["file"] for f in facts})
    bad = 0
    for file, name, change, as_is, changed in SELF_TEST_CALLS:
        reached = sorted(d["name"] for d, _ in defs.resolve(name, file)[0])
        table = dec.choices["MAIN_VIEWS"] if file in dec.choices["MAIN_VIEWS"] else dec.choices["OVERLAY_ENTRY_CALLS"]
        key = file if table is dec.choices["MAIN_VIEWS"] else (file, name)
        saved = table.pop(key)
        if change is not None:
            table[key] = change
        try:
            got = defs.resolve(name, file)
        finally:
            table[key] = saved
        after = sorted(d["name"] for d, _ in got[0])
        what = "taken out of MAIN_VIEWS" if change is None else f"given overlay {change[0]}'s view" \
            if table is dec.choices["MAIN_VIEWS"] else f"given overlay {change[0]} alone in OVERLAY_ENTRY_CALLS"
        good = reached == sorted(as_is) and after == sorted(changed) and (bool(changed) or got[2] is not None)
        bad += not good
        print(f"{'ok' if good else 'FAILED'}: set boot: {file} calls {name}: with the port's choices it reaches "
              f"{', '.join(reached) or 'nothing'}; {what}, {', '.join(after) or 'nothing'}"
              + (f" ({got[2]})" if got[2] else ""))
    # the views themselves: a file of the main program with a view reads names as its view's overlays see memory
    views = [(f, dec.view_of_file(f)) for f in sorted(dec.choices["MAIN_VIEWS"])]
    good = all(v == f"{MAIN}:" + ",".join(map(str, dec.choices["MAIN_VIEWS"][f])) for f, v in views) \
        and dec.view_of_file("src/main/func_80026888.c") == MAIN
    bad += not good
    print(f"{'ok' if good else 'FAILED'}: set boot: the views of the files of MAIN_VIEWS: "
          + ", ".join(f"{f.split('/')[-1]} {v}" for f, v in views))
    print(f"port_calls self-test: {len(SELF_TEST_CALLS) + 1} controls, {plural(bad, 'failure')}")
    return 1 if bad else 0


def run(a) -> int:
    root = a.decomp.resolve()
    if a.tables:
        decomp = Decomp(root, a.set, compare_tables=False)
        if decomp.table_source == "list":
            raise Failure("--tables reads the tables from the ROM's data, which is not extracted here (build.py's "
                          "first run extracts it from your ROM)")
        if decomp.table_source is None:
            raise Failure(f"--tables: {root / 'build.json'} names no data that the ROM fills, so no tables")
        sys.stdout.write(decomp.table_list_text())
        return 0
    for option, path in (("--tsv", a.tsv), ("--externs", a.externs)):
        if path is not None and (path.resolve() == root or root in path.resolve().parents) \
                and not ignored_by_git(root, path.resolve()):
            raise Failure(f"{option} {path}: the file must lie outside the decompilation {root}, or in a folder of "
                          "it that git ignores (notes/)")
    same_flags(root)
    decomp = Decomp(root, a.set)
    clang = shutil.which(a.clang)
    if clang is None:
        raise Failure(f"{a.clang}: not found (name another with --clang)")
    allow = read_allow(a.allow) if a.allow else {}
    file_set = read_file_set(root, a.files_from, a.set)
    outside_program = [f for f in file_set if decomp.area_of_file(f) not in decomp.program_areas()]
    if outside_program:
        raise Failure(f"the file set holds files of overlays that the program {a.set!r} does not have (its overlays: "
                      f"SET_OVERLAYS at the top of tools/port_filelist.py): " + ", ".join(outside_program[:10])
                      + (" ..." if len(outside_program) > 10 else ""))
    report = set()
    for p in a.only:                         # src/main/x.c, ./src/main/x.c, main/x.c or an absolute path
        rel = Path(p)
        if rel.is_absolute():
            if root not in rel.resolve().parents:
                raise Failure(f"--only: {p} is not in {root}")
            rel = rel.resolve().relative_to(root)
        report.add(rel.as_posix() if rel.as_posix().startswith("src/") else f"src/{rel.as_posix()}")
    report = report or set(file_set)
    if report - set(file_set):
        raise Failure("--only: not in the file set: " + ", ".join(sorted(report - set(file_set))))

    renames = pc_renames(root)
    files = sorted(set(decomp.definition_files()) | set(file_set))
    with ProcessPoolExecutor(max_workers=max(1, a.jobs)) as pool:
        facts = list(pool.map(read_file, [(clang, str(root), f, f in report, renames) for f in files], chunksize=8))
    failed = [f for f in facts if "failed" in f]
    if failed:
        raise Failure("clang gave no syntax tree for " + ", ".join(f["file"] for f in failed) + ":\n"
                      + failed[0]["failed"])
    failed = [f for f in facts if "n64_failed" in f]
    if failed:
        raise Failure("clang gave no syntax tree for the N64 view (N64_FLAGS) of "
                      + ", ".join(f["file"] for f in failed) + ":\n" + failed[0]["n64_failed"])

    defs = Definitions(facts, decomp, set(file_set))
    stats = Counter()
    notes = {"tables": defaultdict(list), "crossings": []}
    rows = build_rows(facts, defs, set(file_set), report, stats, notes)
    externs, declared = extern_rows(facts, set(file_set))
    used = set()
    for r in rows:
        key = (r["location"], r["callee"], r["cls"])
        if key in allow and r["effect"] in BLOCKING:
            r["allowed"] = allow[key][1]
            used.add(key)
    blocking = [r for r in rows if r["effect"] in BLOCKING and not r.get("allowed")]

    if a.tsv:
        write_tsv(a.tsv, [("location", "location"), ("caller", "caller"), ("callee", "callee"), ("class", "cls"),
                          ("effect", "effect"), ("caller's view", "view"), ("definition", "definition"),
                          ("defined at", "defined_at"), ("reason", "reason"), ("allowed", "allowed"),
                          ("call", "call")], rows)
    if a.externs:
        write_tsv(a.externs, [("symbol", "symbol"), ("kind", "kind"), ("effect on the PC", "effect"),
                              ("files", "files"), ("types (count, example)", "views")], externs)

    if not a.quiet:
        for r in blocking:
            print(f"{r['location']}: {r['effect']}: {r['callee']} ({r['cls']} {CLASSES[r['cls']]}): {r['reason']}")
    nodef = sorted((k.split(": ", 1)[1], n) for k, n in stats.items() if k.startswith("no C definition: "))
    calls = [r for r in rows if r["cls"] != "N"]
    by_effect = Counter(r["effect"] for r in calls)
    overlays = ", ".join(f"overlay {ov}" for ov in decomp.overlays) or "no overlay"
    print(f"port_calls: set {a.set} (the main program and {overlays}): {plural(len(report), 'file')}"
          + (f" of the set's {len(file_set)}" if a.only else "")
          + f" ({len(files)} read for definitions); {stats['calls']} calls: to a function with a C definition "
          f"{stats['reach a C definition']}, through a function pointer {stats['through a function pointer']} (of "
          f"them through a table of function addresses {stats['through a table']}, which reach "
          f"{stats['functions reached through a table']} functions), to a function with no C definition "
          f"{sum(n for _, n in nodef)}")
    print(f"  {len(calls)} calls flagged (a call through a table once for each function it reaches): "
          + ", ".join(f"{e} {by_effect[e]}" for e in EFFECTS))
    print("\n".join(summary_table(rows)))
    if decomp.table_source:
        listing = table_list(decomp.set_name)
        held = sum(map(len, decomp.tables.values()))
        if decomp.table_source == "rom":
            source = "from the ROM's data, which " + (f"{listing} agrees with" if decomp.table_listed else
                                                      f"is all this tool has: {listing}, the list for a machine "
                                                      "with no ROM, is missing")
        else:
            source = f"from {listing}, since the ROM's data is not extracted here"
        print(f"  tables of function addresses in the data that the ROM fills: {len(decomp.tables)}, holding "
              f"{plural(held, 'function')} (a function once per table), read {source}")
        for table, where in sorted(notes["tables"].items()):
            data = [k for k in decomp.tables if k[1] == table]
            count = len(decomp.tables[data[0]]) if data else 0
            print(f"    calls through {table} ({data[0][0] if data else '?'}, {plural(count, 'function')}): "
                  f"{len(where)} at {', '.join(where)}")
        unused = sorted({k[1] for k in decomp.tables} - set(notes["tables"]),
                        key=lambda n: (decomp.symbols.get(n, 0), n))
        print(f"    tables no call of these files goes through: {len(unused)}"
              + (f" ({', '.join(unused[:12])}{' ...' if len(unused) > 12 else ''})" if unused else ""))
    if notes["crossings"]:
        print(f"  the main program's calls into an overlay by name: {len(notes['crossings'])}")
        for location, callee, name, file, rating in notes["crossings"]:
            print(f"    {location}: {callee} reaches {name} ({file}): {rating}")
    named = [r for r in rows if r["cls"] == "N"]
    if named:
        print(f"  function names declared as variables (class N): {len(named)}: "
              + "; ".join(f"{r['location']} {r['callee']} ({r['effect']})" for r in named))
    if nodef:
        print("  functions with no C definition (port.h and port_decls.h names, compiler builtins, replaced code): "
              + ", ".join(f"{name} {n}" for name, n in nodef))
    unpaired = [(f["file"], line, callee) for f in facts if f["file"] in report
                for line, callee in f.get("n64_unpaired", ())]
    print(f"  calls with no partner in the N64 view (written only for the PC): {len(unpaired)}"
          + (": " + ", ".join(f"{file}:{line} {callee}" for file, line, callee in unpaired[:20])
             + (" ..." if len(unpaired) > 20 else "") if unpaired else ""))
    errors = sum(len(f["errors"]) for f in facts if f["file"] in report)
    if errors:
        print(f"  clang errors in these files: {errors} (a call that clang could not build is 'not rated')")
    if defs.ambiguous:
        print("  names with more than one global definition (the one in the set is used): "
              + "; ".join(f"{n}: {', '.join(fs)}" for n, fs in sorted(defs.ambiguous.items())))
    kinds = Counter(r["kind"] for r in externs)
    print(f"  extern variables declared in the set: {declared}; with more than one type: {len(externs)} ("
          + ", ".join(f"{k} {kinds[k]}" for k in EXTERN_KINDS) + ")")
    if a.allow:
        # An entry that matches no blocking call is reported (a call fixed, or moved to another line by an edit).
        stale = [(n, loc, callee, cls) for (loc, callee, cls), (n, _) in allow.items()
                 if (loc, callee, cls) not in used and loc.rsplit(":", 1)[0] in report]
        allowed = sum(1 for r in rows if r.get("allowed"))
        print(f"  allowed by {a.allow}: {plural(allowed, 'row')}; its entries that match no blocking row: {len(stale)}")
        for n, loc, callee, cls in sorted(stale):
            print(f"{a.allow}:{n}: no row of class {cls} rated crash or wrong value at {loc} for {callee}",
                  file=sys.stderr)
    print(f"  blocking (crash or wrong value, not allowed): {len(blocking)}")
    if notes.get("problems"):
        # only for a set whose list tools/port_filelist.py gave with errors (LIST_ERRORS)
        print(f"  calls this tool cannot follow, because tools/port_filelist.py --set {a.set} gave its list with "
              f"{plural(len(LIST_ERRORS[a.set]), 'error')} (a finding, exit status 1):")
        print("\n".join(f"    {line}" for problem in notes["problems"] for line in problem.split("\n")))
    # The total above falls when a call stops compiling, so the summary says beside it how much does not.
    broken = [f for f in facts if f["file"] in report and f["errors"]]
    flagged = {r["location"] for r in rows}
    wrong = {f"{f['file']}:{line}" for f in broken for line, _ in f["errors"]}
    bare = sum(1 for f in broken for c in f["calls"]
               if (at := f"{f['file']}:{c['line']}") in wrong and at not in flagged)
    print(f"  not counted above: {plural(len(broken), 'file')} that clang cannot compile for the PC; calls in them: "
          f"{by_effect[NOT_RATED]} not rated (class X), and {bare} without a row on a line with a compile error")
    return 1 if blocking or notes.get("problems") else 0


if __name__ == "__main__":
    sys.exit(main())
