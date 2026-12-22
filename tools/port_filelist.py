"""Lists the decompilation's C files that the PC port's developer program compiles.
Adapted from tools/port_filelist.py of the WCW/nWo Revenge decompilation (its port-groundwork branch, written for
Turnbuckle Dive).

    cd source
    python3 tools/port_filelist.py --set match                   the files, one per line, sorted
    python3 tools/port_filelist.py --set boot                    the same for the whole game from a natural boot
    python3 tools/port_filelist.py --set devboot                 the developer boot: the main program, overlays 1, 2, 4
    python3 tools/port_filelist.py --set menus                   the boot through the menus to a match: overlays 1 to 4
    python3 tools/port_filelist.py --explain src/main/bcopy.c    how the walk reached one file
    python3 tools/port_filelist.py --surface                     what the listed files use outside the list
    python3 tools/port_filelist.py --self-test                   the negative controls, on copies of the inputs
    python3 tools/port_filelist.py --set match --output FILE --depends FILE      (for a build system)

Final Mutiny, the PC port, compiles the game's own C from this decompilation's src/. Its developer program starts a
match straight from the boot. It has the main program (src/main, always in memory on the N64) and overlay 4 (src/ovl4,
the match), and none of the overlays that hold the title, the menus and create-a-wrestler (overlays 1, 2, 3 and 5).
That is the set "match". The set "boot" is the whole game from a natural boot: the main program and all five overlays.
The set "devboot" is the port's developer boot: the natural boot as far as the title and its demo match, the main
program with overlays 1 and 2 (the front end; the logos, the intro and the title) and overlay 4 (the match).
The set "menus" goes on from there through the menus (overlay 3) to a match: the main program with overlays 1 to 4,
everything but create-a-wrestler (overlay 5).
A program needs only the files its start-up reaches. This tool finds them: it starts from the functions the program
calls itself (the roots, in SETS below) and follows every name a file uses to the file that defines it, file by file.
It prints the files as paths relative to the decompilation (src/main/bcopy.c), and a summary on standard error.

How it works:
1. It reads every C file of src/ as the port's compiler sees it: with TARGET_PC, NON_MATCHING, AVOID_UB and
   F3DEX_GBI_2 defined and the macros of include/ expanded. For each function it notes the names that the function
   uses but does not declare itself: the functions it calls or takes the address of, the variables it reads or writes.
2. It finds what each name is: a function of a C file (a static one only for its own file), another name of a function
   (a build.json symbol at a function's address), a variable (a build.json symbol, a label in asm/data/ or a C
   definition), a function the port supplies (declared in include/port.h), or a name that only the PC has (declared
   in include/port_decls.h; the tool reads both headers on their own, with common.h's typedefs). A name D_XXXXXXXX
   whose address lies in the main program's data counts as a variable too, read by its address, even when it is no
   symbol or label: PC code may name a place inside a labelled block that way (so a removed build.json symbol there
   goes unnoticed; the list does not change, because the data is followed from the address). A name that is none of
   these is an error: the tool names the file and line that use it, still prints the list it found, and exits with 1,
   because the list may be missing a function.
3. The five overlays are loaded at two addresses and share them: the same address holds a function of one overlay,
   data of a second and the BSS (the variables that start as zero) of a third. The tool reads where each overlay lies
   from build.json's segments, and reads a name as the file that uses it sees memory: a file of the main program sees
   the overlays that the set's program has (overlay 4 for the match), and a file of an overlay sees its own overlay.
   So a name at an address where several overlays have a function means overlay 4's function (func_800EE640, not
   overlay 1's func_800EE640_ovl1). Overlay 4's names spell out their address, so in a file that cannot see overlay 4
   such a name stands for the function an overlay the file can see has there (func_800D9960 is overlay 1's entry
   func_800D9960_ovl1 in a program with overlay 1 but not overlay 4); a name with an overlay's mark (_ovl1) names that
   overlay's function alone. A name that only an overlay outside the program can give a meaning is an error
   that names the file and line: a function of such an overlay (also a name func_... at an address where overlay 4
   has data but such an overlay's function starts), or, in a file of the main program, an address inside overlay 4's
   code where no function starts (there another overlay has its data or BSS). In a file of overlay 4 such an address
   is overlay 4's own name (its C reaches a table of its data from an address below the table), which --surface
   lists; it is an error when a function of another overlay starts there, or when files of another overlay use the
   name too (then it is their name for their data or BSS).
   In a program with several overlays (the set "boot") three more rules hold, each an error at the file and line:
   - Overlay 1 is loaded beside overlay 2, 3 or 5, so files of overlay 1 see those three, and each of them sees
     overlay 1; overlays 2, 3, 4 and 5 never meet one another, and overlay 4 never meets overlay 1 (the tool works
     this out from where they lie). A name that more than one overlay of the file's view gives a meaning is an
     error: the tool does not choose which is loaded. A file of the main program sees every overlay of the set,
     unless MAIN_VIEWS gives it the ones it runs beside (func_8001BDDC runs in the match, so its func_800EE640 is
     overlay 4's, not overlay 1's func_800EE640_ovl1). A call of the address where the overlays of a slot each have a
     function (func_800007AC's call of the entry 0x800D9960) reaches each of them only where OVERLAY_ENTRY_CALLS says
     so.
   - A data name in the overlays' range that files of two overlays that never meet both use, at an address in the
     memory of one of them (its code, data or BSS, from the overlay table), is a collision: each means its own memory
     by it, and on the PC a name is one variable. Every use in both overlays is an error. A name in the memory of
     neither (overlay 1's, used by files of overlays 2 and 3) is the same memory for both.
   - The overlay table must agree with build.json: each overlay's row (OVERLAY_TABLE_ROWS) gives where its BSS ends,
     and its load address is where its entry starts. Each set's roots must hold the entry of each of its overlays.
4. Data can hold function addresses: the .word entries of the main program's data in asm/data/, and every word of
   the data of each overlay of the set (assets/ovl4_data.bin for overlay 4) that is the address where a function of
   the main program or of an overlay starts, as that overlay sees memory (overlay 2's data with overlay 2's functions
   and overlay 1's). Each such word belongs to the label it lies in (an asm/data label in the main program, a
   build.json symbol in an overlay's data, but not one of NOT_LABELS), and a file that uses the label reaches every
   function in its data, also through other data that the data points at. A run of function addresses that goes on
   past the next label is an error, because a label inside a table would cut it in two. A label can also follow an
   empty entry of a table (a word that is 0), which that check cannot see, so every word of data that holds a
   function's address must be reached: by the walk, or from data that a replaced file uses (libmus's tables in the
   main program's data). A word that nothing reaches is an error, because the functions after a cut would be
   missing. So is a word that only replaced files' data reaches and that holds the address of a function the port
   compiles and the list lacks: the port's code would have to call it. The overlay table in the main program's data
   is the exception: its words are load addresses, which the walk does not follow (OVERLAY_TABLE_LABELS below).
5. The walk does not go into code the port replaces: the Nintendo SDK apart from the parts KEEP_SDK_LIBRARIES and
   KEEP_SDK_FUNCTIONS keep, and the game files in REPLACED_GAME_FILES.
6. It checks its inputs: build/game.ld (which build.py writes from build.json) must define the same symbols as
   build.json and place each C object at its function's address in its segment; each row of the table in
   docs/sdk_functions.md must be one the tool can read in full, with a library from the table's list of values, and
   name a function of the main program at its address, every line of the table must be such a row, and the table must
   have SDK_TABLE_ROWS rows; and every name in the port's choices below must be one the decompilation has.

--surface prints, instead of the list, one tab-separated row for each of these:
    replaced       a replaced file and the names the listed files use in it, which the port must supply
    crossing       a place where a file of the main program uses a function of an overlay by name (the main program is
                   always loaded, the overlay is not), with the function it means and whether the file declares the
                   name as a variable: it then reads the function's address as data
    entry call     a call of OVERLAY_ENTRY_CALLS, with the function of each overlay that it reaches (only for a program
                   with more than one overlay, as the next row)
    view           a listed file of the main program that MAIN_VIEWS gives a view of its own, with the overlays it sees
    collision      a name that two overlays that never meet both use for their own memory, with its uses
    overlay data   a data name in the overlays' address range that a file of the main program uses
    table          a data name whose function addresses the walk followed, with the functions
    overlay table  a label of the overlay table, with its words that the walk did not follow
    not followed   a label of data that holds function addresses and that no listed file uses, with the files that
                   use it and whether data that replaced files use reaches its words
    (other kinds)  every name of each other kind: data (which the port must fill from the ROM), port names (declared
                   only in port.h or port_decls.h), inline helpers of the headers, ROM addresses, addresses inside the
                   main program's code that are not where a function starts, and an overlay's names for an address
                   inside its own code

Needs Python 3.8 or later and a decompilation that has been set up: build.py's first run extracts asm/data/ and
assets/ from your ROM (splat) and writes build/game.ld (without it the tool goes by build.json alone). The tool only
reads the decompilation. It writes nothing but the files named by --output and --depends, which must lie outside the
decompilation, and those only when the list is complete; --self-test works in a temporary folder.

Exit status:
    0  the list is complete: every name was found and the inputs agree
       (--explain: and the file was reached; --self-test: every control behaved as expected)
    1  a name could not be found, a listed file uses a name of an overlay that the program does not have or that
       more than one overlay of its view gives a meaning, a name is a collision, or a word of data that holds a
       function's address is reached by nothing, so the list may be short or the program could not link (--explain:
       also when the file was not reached; --self-test: a control did not behave as expected)
    2  the inputs are missing or disagree, for example build/game.ld does not match build.json, a label splits a table
       of function addresses, an overlay's address lies in a label of the main program's data that
       OVERLAY_TABLE_LABELS does not name, a row of docs/sdk_functions.md's table cannot be read or the table has
       another number of rows than SDK_TABLE_ROWS, a name in the port's choices is not in the decompilation, the
       overlay table disagrees with build.json, or a C file names a symbol of NOT_LABELS; also
       a wrong command line, and a fault in this tool (--self-test: the tool cannot run on the decompilation itself)
"""
from __future__ import annotations

import argparse
import bisect
import itertools
import json
import os
import re
import shutil
import signal
import struct
import subprocess
import sys
import tempfile
import traceback
from collections import defaultdict, deque
from dataclasses import dataclass, field
from pathlib import Path
from typing import Callable

# =====================================================================================================================
# The port's choices: which program, where it starts, and which code the port replaces with its own. Everything else
# the tool works out from the decompilation's own files.
# =====================================================================================================================

# The macros the port defines when it compiles a game file (fm_game_code() in Final Mutiny's CMakeLists.txt). The
# tool must read the code that the port's compiler reads: the PC side of every "#ifdef TARGET_PC". The port's
# settings are copied into three tools: here, and as PC_FLAGS in tools/port_check.py and tools/port_calls.py. When
# fm_game_code() changes, change all three.
PC_DEFINES = ("TARGET_PC", "NON_MATCHING", "AVOID_UB", "F3DEX_GBI_2")

# Where each program starts: the game functions it calls itself, the roots of the walk.
SETS = {
    # The port's developer program, which starts a match without the menus.
    # - func_80026888 is the main loop. It first makes four calls, which set up the graphics (func_80001340), the
    #   audio (func_80003420), the controllers (func_800056C0) and the tables of the game's resources (func_80003AB0).
    #   Then, in every pass that runs the match, it stops the music, hands over the frame, copies overlay 4 from the
    #   ROM (func_8000073C) and calls its entry (func_800007AC). With the loop as a root, the list holds the loop's
    #   own file and those two, whichever way the port comes to replace the loading of overlays.
    # - The four calls and overlay 4's entry func_800D9960 are roots of their own as well, so that the list stays
    #   the same if the port replaces the loop (the walk reaches them from the loop too).
    # - func_800119A4 builds the animation table. On the N64 only overlay 1 calls it (func_800D997C_ovl1), so the
    #   program calls it itself before the match.
    # - func_8000B280 and func_8000B9B0 fill the roster tables, func_8000BAD8 builds one wrestler's record (the
    #   program calls it twice) and func_8000B314 frees the roster tables. On the N64 only the menus call them
    #   (overlays 1 and 3).
    "match": ("func_80026888", "func_80001340", "func_80003420", "func_800056C0", "func_80003AB0", "func_800119A4",
              "func_8000B280", "func_8000B9B0", "func_8000BAD8", "func_8000B314", "func_800D9960"),
    # The whole game from a natural boot: the logos, the intro, the title, the menus, create-a-wrestler and the match.
    # - func_80026888, the main loop, and its four boot calls, as for the match.
    # - The entry of each overlay: the function at the address that the overlay table gives as the overlay's load
    #   address (the third word of its row: D_80052DA0, D_80052DC4, D_80052DE8, D_80052E0C and D_80052E30 in the C).
    #   The main loop hands each row to func_800007AC, which calls the address 0x800D9960 by name (func_800D9960).
    #   While overlay 2, 3 or 5 is loaded, overlay 1 lies at that address beside it, so the call reaches overlay 1's
    #   entry func_800D9960_ovl1; overlay 1 then calls the address 0x80106760 (func_800DA0B0_ovl1 names it
    #   func_80106760_ovl2), the entry of whichever of overlays 2, 3 and 5 is loaded: func_80106760_ovl2,
    #   func_80106760_ovl3 and func_80106760_ovl5. While overlay 4 is loaded, the call of func_800007AC reaches
    #   overlay 4's entry func_800D9960. The walk reaches them all from the loop too; as roots of their own, the list
    #   stays the same when the port replaces the loading of overlays.
    "boot": ("func_80026888", "func_80001340", "func_80003420", "func_800056C0", "func_80003AB0",
             "func_800D9960_ovl1", "func_80106760_ovl2", "func_80106760_ovl3", "func_80106760_ovl5", "func_800D9960"),
    # The port's developer boot (--dev-boot, step 16 phase B): the natural boot as far as overlays 1 and 2 take it,
    # the logos, the intro and the title, and the title's demo match (overlay 4). Pressing Start on the title loads
    # the menus (overlay 3), which this program does not have yet (step 16 phase C).
    # - func_80026888, the main loop, and its four boot calls, as for the match.
    # - The entries of overlays 1, 2 and 4, as for the set "boot": overlay 1's entry func_800D9960_ovl1, which calls
    #   overlay 2's entry func_80106760_ovl2, and overlay 4's entry func_800D9960.
    "devboot": ("func_80026888", "func_80001340", "func_80003420", "func_800056C0", "func_80003AB0",
                "func_800D9960_ovl1", "func_80106760_ovl2", "func_800D9960"),
    # The boot through the menus to a match (step 16 phase C): the developer boot and the menus, overlay 3, whose entry
    # func_80106760_ovl3 overlay 1 calls once the title's Start has loaded it. Create-a-wrestler (overlay 5) is left
    # out: its functions that the set reaches are stand-ins (STAND_INS).
    "menus": ("func_80026888", "func_80001340", "func_80003420", "func_800056C0", "func_80003AB0",
              "func_800D9960_ovl1", "func_80106760_ovl2", "func_80106760_ovl3", "func_800D9960"),
}

# The overlays each set's program has beside the main program, by their numbers in build.json's segments. A file of
# another overlay is never listed, and a listed file that uses one of its names is an error. Which overlays can be in
# memory at the same time the tool works out from where they lie (Decomp.together()): overlay 1 beside each of 2, 3
# and 5, and no other two. A name that more than one overlay of a file's view gives a meaning is an error, so the
# order here decides nothing.
SET_OVERLAYS = {"match": (4,), "boot": (1, 2, 3, 4, 5), "devboot": (1, 2, 4), "menus": (1, 2, 3, 4)}

# The overlays of which a set lists every C file that the port compiles, also those that the walk does not reach
# from the roots. In overlay 4 the walk leaves 19 files unreached (small functions that no call and no table of the
# developer program names); the port compiles the whole overlay, so they are fixed for the PC with the rest. Each
# such file is added after the walk, as a root of its own, and what it uses is followed like any other file's. A
# custom run (--root, --redirect) does not add them, and --roots-only leaves them out.
SET_WHOLE_OVERLAYS = {"match": (4,), "boot": (1, 2, 3, 4, 5), "devboot": (1, 2, 4), "menus": (1, 2, 3, 4)}

# The overlay table: the labels of the main program's data (asm/data) that hold it. It has one row of nine words for
# each overlay (overlays 1 to 5, in that order): where the overlay starts and ends in the ROM, the address it is
# loaded at, and where its code, its data and its BSS start and end. The main loop hands a row to func_8000073C,
# which copies the overlay from the ROM, and to func_800007AC, which calls its entry by name (func_800D9960). So the
# words of this table that are the address of an overlay's first function (written func_800D9960 and func_80106760
# in asm/data) are load addresses and limits, not calls: overlay 1's BSS ends where overlay 2's code starts, for
# example. The walk follows no word of these labels that is an address in the overlays' range. Any other word of the
# main program's data that is the address where an overlay function starts stops the tool (exit status 2): nobody
# has decided what it means there.
# The rows do not start at these labels (the C code names them D_80052DA0, D_80052DC4, D_80052DE8, D_80052E0C and
# D_80052E30, build.json symbols inside the labels), the first label starts with 31 words of another table, and the
# last label holds the end of overlay 5's row.
OVERLAY_TABLE_LABELS = frozenset({"D_80052D24", "D_80052DB0", "D_80052DD4", "D_80052DF8", "D_80052E1C", "D_80052E40"})

# The overlay table's rows: for each overlay, the build.json symbol where its row starts (the names the C code gives
# them). The tool checks each row against build.json's segments (where the overlay lies in the ROM, where its code and
# its data are loaded) and stops when they disagree. It takes from the row what build.json does not have: where the
# overlay's BSS ends. An overlay's memory runs from its code's start to its BSS's end. The row's load address is
# where the overlay's entry starts: the function that each set's roots must hold for each of its overlays.
OVERLAY_TABLE_ROWS = {1: "D_80052DA0", 2: "D_80052DC4", 3: "D_80052DE8", 4: "D_80052E0C", 5: "D_80052E30"}

# Calls of the loaded overlay's entry points: a call of an address where several overlays that share a load address
# each have a function, by a name that spells out the address. It reaches the function of whichever of them is loaded
# at that moment, so the walk follows it to that function of each of them that the set's program has (and --surface
# lists it as an "entry call"), whatever overlay the name itself belongs to. (the calling file, the name) -> the
# overlays. The tool checks that the file uses the name and that a function of each overlay starts at its address.
# - func_800007AC, which the main loop calls after it has loaded an overlay, calls 0x800D9960 (func_800D9960), the
#   load address of overlays 1 and 4: overlay 1's entry while overlay 2, 3 or 5 is loaded beside overlay 1, and
#   overlay 4's entry after the match is loaded.
# - Overlays 2, 3 and 5 each start with three small functions at the same addresses, which overlay 1 calls by address:
#   func_800DA0B0_ovl1 calls 0x80106760, the load address (its C names it func_80106760_ovl2), func_800DA26C_ovl1 calls
#   0x8010677C (func_8010677C_ovl2) and func_800DAAE8_ovl1 calls 0x80106798 (func_80106798_ovl2). Each reaches the
#   function of whichever of the three the main loop loaded.
# The PC's code of such a file chooses the loaded overlay's function itself (it asks port_loaded_overlay) and calls
# it by its marked name: in that file, a name with the mark of one of the call's overlays, starting at the call's
# address, stands for that overlay's function alone (func_80106760_ovl3 in func_800DA0B0_ovl1.c).
OVERLAY_ENTRY_CALLS = {("src/main/func_800007AC.c", "func_800D9960"): (1, 4),
                       ("src/ovl1/func_800DA0B0_ovl1.c", "func_80106760_ovl2"): (2, 3, 5),
                       ("src/ovl1/func_800DA26C_ovl1.c", "func_8010677C_ovl2"): (2, 3, 5),
                       ("src/ovl1/func_800DAAE8_ovl1.c", "func_80106798_ovl2"): (2, 3, 5)}

# Functions of an overlay that a set's program does not have, which the port gives a stand-in of its own (Final Mutiny's
# src/stand_ins_match.c and src/stand_ins_boot.c): set -> the functions. A listed file's use of such a function is
# then no error; the walk does not go into it, --surface lists it as a "stand-in", and the summary counts them. Each
# name must be a function of an overlay outside the set. A stand-in stops the program with its name when it runs, so the
# list may hold functions that the program reaches only on paths it never takes.
# - match: func_800007AC calls the loaded overlay's entry by name (OVERLAY_ENTRY_CALLS): overlay 1's while overlay 1 is
#   loaded, which the match program never runs (its main loop skips overlays 2, 3 and 5, so the entry is only called
#   with overlay 4 loaded).
# - devboot: overlay 1's calls of overlays 3 and 5. The second slot's three entries (func_800DA0B0_ovl1,
#   func_800DA26C_ovl1, func_800DAAE8_ovl1, by port_loaded_overlay) and func_8010684C_ovl5 run only while overlay 3 or
#   5 is loaded, which the developer boot stops at (Final Mutiny's src/overlay.c). The others are the menus' functions
#   that overlay 1 calls in the menus' states and screens (func_800E8F74_ovl1, func_800EA774_ovl1 and the rest; wave B1
#   g3's notes): overlay 1 runs those states only beside overlay 3 (inferred; a stand-in stops the program if not).
# - menus: overlay 1's calls of overlay 5 (create-a-wrestler), which the menus' set leaves out: the second slot's three
#   entries, which run only while overlay 5 is loaded, and func_8010684C_ovl5.
STAND_INS = {"match": ("func_800D9960_ovl1",),
             "devboot": (
                 "func_80106760_ovl3", "func_8010677C_ovl3", "func_80106798_ovl3", "func_80106760_ovl5",
                 "func_8010677C_ovl5", "func_80106798_ovl5", "func_8010684C_ovl5", "func_801091F0_ovl3",
                 "func_80109238_ovl3", "func_8010AD64_ovl3", "func_8010B254_ovl3", "func_8010B428_ovl3",
                 "func_8010B468_ovl3", "func_801100B4_ovl3", "func_80110FD0_ovl3", "func_80118064_ovl3",
                 "func_8011B9E8_ovl3", "func_8012D2EC_ovl3", "func_8012E2F4_ovl3", "func_8012E670_ovl3",
                 "func_80130B38_ovl3", "func_80133FBC_ovl3", "func_80135728_ovl3", "func_80135EE8_ovl3",
                 "func_80136CC8_ovl3", "func_80137714_ovl3", "func_80138360_ovl3", "func_801392F0_ovl3",
                 "func_80139DCC_ovl3", "func_8013B24C_ovl3", "func_8013BA38_ovl3", "func_8013CD50_ovl3",
                 "func_801409E0_ovl3", "func_80141284_ovl3", "func_8014419C_ovl3", "func_80144FE0_ovl3",
                 "func_801453D4_ovl3", "func_80145FC4_ovl3"),
             "menus": ("func_80106760_ovl5", "func_8010677C_ovl5", "func_80106798_ovl5", "func_8010684C_ovl5")}

# Which overlays a file of the main program sees (file -> overlays). The main program is always in memory, and its
# code runs while one overlay or another is loaded. A file named here sees only these of the set's overlays; every
# other file of the main program sees all of them. A name that a file uses and that more than one overlay of its view
# gives a meaning (where a function starts in more than one, or an address in the memory of more than one) is an error
# at its line, so that the tool never picks one of them on its own: name the file here, with the reason.
# - func_8000ABC8 sets up overlay 1's tables: it calls overlay 1's func_800E74B8_ovl1, func_800E76D0_ovl1,
#   func_800E7B54_ovl1 and func_800E7BF8_ovl1 by their addresses, and clears overlay 1's BSS (D_80104D28, D_80105818,
#   D_80106520, D_8010665C). At those addresses overlay 4 has its code.
# - func_80025BA8 calls overlay 1's func_800D9AB0_ovl1 by its address.
# - func_8001BDDC calls overlay 4's func_800EE640 and func_800EE69C; overlay 1 has a function at 0x800EE640 too,
#   func_800EE640_ovl1. Overlay 1 reaches this file as well (func_800DA568_ovl1 -> func_8001B320), and the call is
#   guarded by D_8007AC04 and D_8007D794, not by the game mode. So the view (4,) is an assumption, not a fact: that
#   the call runs only in the match (inferred; to be checked when the game runs).
# - func_8001A6AC and func_8001A7B0 read overlay 4's D_801594D8: the match's variable in overlay 4's BSS, where
#   overlays 2, 3 and 5 have BSS too.
# Not named here, although they use overlay 4's names, because overlay 1 calls them too and the tools must read them
# beside it (step 16 review, F2): func_80015540 (its call of func_8012DDD8 is guarded by D_80097FD8 == 1, the match),
# func_800140B4 (func_800DA2EC_ovl1 calls it, and it reads D_801594D8 every time) and func_80017780 (D_8016B9D0).
MAIN_VIEWS = {"src/main/func_8000ABC8.c": (1,), "src/main/func_80025BA8.c": (1,), "src/main/func_8001BDDC.c": (4,),
              "src/main/func_8001A6AC.c": (4,), "src/main/func_8001A7B0.c": (4,)}

# build.json symbols that lie in an overlay's data and are not labels there: names that the original code gives a word
# inside a table that the C reads from the table's own name (splat named them after the code's loads). As labels they
# would cut the table in two. No C file may name them (in its text, comments left out): the tool stops when one does.
# - D_8014710C and D_80147110: the second and third words of the rows of overlay 5's table D_80147108, which
#   func_801077D8_ovl5 reads as D_80147108[i].unk4 and D_80147108[i].unk8.
NOT_LABELS = frozenset({"D_8014710C", "D_80147110"})

# The Nintendo SDK code that the port compiles from the decompilation, chosen by the "library" column of the table
# "The functions" in docs/sdk_functions.md, or by the function's name in the decompilation (the table's second
# column). The port replaces every other SDK function with its own code or LUS's.
# - libultra's gu library (matrices, vectors, sinf and cosf, sqrtf, guRandom): LUS only declares it, and the match must
#   compute what the N64 computes, bit for bit (positions, angles, random numbers). Six of its routines were written in
#   assembly (func_80038820 guMtxIdentF, func_80038880 guMtxF2L, func_80038900 guMtxCatF, func_80038A00 guScaleF,
#   func_80038A60 guNormalize, func_80038AC0 guTranslateF); the PC compiles their C versions (docs/port.md, "The
#   hand-written routines on the PC").
KEEP_SDK_LIBRARIES = frozenset({"libultra (gu)"})
# - bcopy, bzero and func_80036600 (bcmp): game code calls them by name, and they have PC versions (docs/port.md).
#   port.h renames the first two port_bcopy and port_bzero, because the port's program must not define a function
#   under a C library name.
# - func_80040280 (__floatdisf, s64 to f32, from the N64 compiler's runtime): the game calls it by name
#   (func_80011554), and it drops the bits below the 24th where a PC conversion rounds them (docs/port.md).
# - func_8003FFC0 (__divdi3, 64-bit signed division, from the same runtime): lldiv calls it by name (docs/port.md).
# - libultra's printf code: strchr, ldiv and lldiv, which include/port.h renames n64_strchr, n64_ldiv and n64_lldiv
#   as functions the game defines itself; _Printf, _Ldtob and _Litob, which call them; and the rest of that code,
#   which those call or which calls them: _Putfld, _Ldunscale, _Genld, func_80036AD0 (sprintf), func_80036B28
#   (proutSprintf), func_8003D7C0 (strlen) and func_8003D7E4 (memcpy). No file of the match reaches any of them;
#   create-a-wrestler (overlay 5) calls sprintf.
KEEP_SDK_FUNCTIONS = frozenset({"bcopy", "bzero", "func_80036600", "func_80040280", "func_8003FFC0",
                                "strchr", "ldiv", "lldiv", "_Printf", "_Ldtob", "_Litob",
                                "_Putfld", "_Ldunscale", "_Genld", "func_80036AD0", "func_80036B28", "func_8003D7C0",
                                "func_8003D7E4"})

# Rows of that table that stay game code: none. (The table has a row for every SDK function and for nothing else. A
# row that turns out to be the game's own code is named here until the table is corrected. Written with braces, so
# that tools/port_calls.py can read it from this file's text.)
SDK_ROWS_THAT_ARE_GAME = frozenset({})

# How many rows that table has. A row taken out of the table would make its function game code without a word, so the
# tool stops (exit status 2) when the count differs. Change the number when a row is added or taken out on purpose.
SDK_TABLE_ROWS = 451

# The game's own files that the port replaces, each named by the function of the main program that it holds (the file
# src/main/<name>.c). The walk stops at them as it stops at replaced SDK code. tools/port_calls.py reads this table
# too. They are N64 start-up, thread and scheduler code, which a PC program cannot run as it is.
REPLACED_GAME_FILES = {
    "main": "the N64 entry point: it starts the first thread (func_800004D0); the port has its own",
    "func_800004D0": "the first thread: it starts the PI manager and the scheduler, then the main loop's thread "
                     "(func_80026830), and ends as the idle loop that calls guRandom",
    "func_80026830": "creates and starts the thread of the main loop func_80026888; the port calls the loop's "
                     "functions itself",
    "func_80000F98": "one of the two task threads of the game's scheduler (func_80000A90 starts both): it loads tasks "
                     "into the N64's RSP; the port hands display lists to LUS's renderer and has its own audio",
    "func_800010F4": "the scheduler's other task thread, which runs the display-list tasks and shows the finished "
                     "frames; replaced like func_80000F98",
    "func_800012B0": "waits, for func_800010F4, until the frame buffer a task draws to is neither on screen nor the "
                     "next to be shown; LUS shows the frames",
    "func_800005BC": "removes a client from the N64 scheduler, which the port does not have; nothing calls it",
}

# =====================================================================================================================
# A small C reader: tokens, the preprocessor and declarations. It understands the C this decompilation is written in,
# not all of C: enough to tell a name that a function uses from one that it declares.
# =====================================================================================================================


class InputError(Exception):
    """The decompilation's files are missing or disagree in a way that stops the tool (exit status 2)."""


def plural(n: int, word: str) -> str:
    """'1 file', '2 files'."""
    return f"{n} {word}{'s' * (n != 1)}"


_TOKEN = re.compile(r"""
    (?P<nl>\n)
  | (?P<splice>\\\n)
  | (?P<ws>[ \t\r\f\v]+)
  | (?P<bc>/\*.*?\*/)
  | (?P<lc>//[^\n]*)
  | (?P<str>"(?:\\.|[^"\\\n])*")
  | (?P<chr>'(?:\\.|[^'\\\n])*')
  | (?P<num>\.?\d(?:[eEpP][+-]|[\w.])*)
  | (?P<id>[A-Za-z_]\w*)
  | (?P<p>\.\.\.|<<=|>>=|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[-+*/%&|^]=|\#\#|[][(){}.,;:?~!%^&*+\-=<>|/#])
  | (?P<other>.)
""", re.S | re.X)


@dataclass
class Tok:
    kind: str   # id, num, str, chr, p (punctuation), nl (end of a line), eof
    text: str
    line: int
    pos: int = 0     # offset in the file: tells "NAME(" from "NAME (" in a #define


def lex(text: str) -> list[Tok]:
    """The tokens of a C file, with an 'nl' token at the end of each logical line (for the directives)."""
    out: list[Tok] = []
    line = 1
    for m in _TOKEN.finditer(text):
        kind = m.lastgroup
        s = m.group()
        if kind == "nl":
            out.append(Tok("nl", "\n", line, m.start()))
            line += 1
            continue
        if kind in ("splice", "bc"):
            line += s.count("\n")
            continue
        if kind in ("ws", "lc"):
            continue
        if kind == "other":
            kind = "p"
        out.append(Tok(kind, s, line, m.start()))
    out.append(Tok("nl", "\n", line, len(text)))
    return out


@dataclass
class Macro:
    params: list[str] | None   # None: an object-like macro
    variadic: bool
    body: list[Tok]


def _c_integer(text: str) -> int:
    """The value of a C integer constant such as 0x1E0, 0755 or 16u."""
    digits = text.rstrip("uUlL")
    if digits[:2] in ("0x", "0X"):
        return int(digits[2:], 16)
    if digits[:2] in ("0b", "0B"):
        return int(digits[2:], 2)
    if len(digits) > 1 and digits[0] == "0":
        return int(digits[1:], 8)
    return int(digits, 10)


def _c_divide(a: int, b: int) -> int:
    """a / b as C computes it: the quotient rounded towards zero."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


# The binary operators of an #if expression: how tightly each binds (the ternary a ? b : c binds loosest of all) and
# what it computes.
_IF_OPERATORS = {
    "||": (1, lambda a, b: int(bool(a) or bool(b))),
    "&&": (2, lambda a, b: int(bool(a) and bool(b))),
    "|": (3, lambda a, b: a | b),
    "^": (4, lambda a, b: a ^ b),
    "&": (5, lambda a, b: a & b),
    "==": (6, lambda a, b: int(a == b)),
    "!=": (6, lambda a, b: int(a != b)),
    "<": (7, lambda a, b: int(a < b)),
    "<=": (7, lambda a, b: int(a <= b)),
    ">": (7, lambda a, b: int(a > b)),
    ">=": (7, lambda a, b: int(a >= b)),
    "<<": (8, lambda a, b: a << b),
    ">>": (8, lambda a, b: a >> b),
    "+": (9, lambda a, b: a + b),
    "-": (9, lambda a, b: a - b),
    "*": (10, lambda a, b: a * b),
    "/": (10, _c_divide),
    "%": (10, lambda a, b: a - _c_divide(a, b) * b),
}


class _IfExpression:
    """Evaluates the expression of an #if or #elif line, after macro expansion, with C's operators and precedence.
    Raises ValueError, IndexError or ZeroDivisionError on an expression it cannot evaluate."""

    def __init__(self, toks: list[Tok]):
        self.toks = toks
        self.i = 0

    def value(self) -> int:
        v = self._conditional()
        if self.i != len(self.toks):
            raise ValueError(f"unexpected {self.toks[self.i].text}")
        return v

    def _peek(self) -> str:
        return self.toks[self.i].text if self.i < len(self.toks) else ""

    def _take(self, want: str | None = None) -> Tok:
        t = self.toks[self.i]
        if want is not None and t.text != want:
            raise ValueError(f"{want} expected")
        self.i += 1
        return t

    def _conditional(self) -> int:
        v = self._binary(1)
        if self._peek() == "?":
            self._take()
            a = self._conditional()
            self._take(":")
            b = self._conditional()
            v = a if v else b
        return v

    def _binary(self, level: int) -> int:
        """An expression of operators that bind at least as tightly as `level`, read from left to right."""
        v = self._unary()
        while self._peek() in _IF_OPERATORS and _IF_OPERATORS[self._peek()][0] >= level:
            precedence, compute = _IF_OPERATORS[self._take().text]
            v = compute(v, self._binary(precedence + 1))
        return v

    def _unary(self) -> int:
        t = self._take()
        if t.kind == "p" and t.text in ("!", "-", "+", "~"):
            v = self._unary()
            return {"!": int(not v), "-": -v, "+": v, "~": ~v}[t.text]
        if t.text == "(":
            v = self._conditional()
            self._take(")")
            return v
        if t.kind == "num":
            return _c_integer(t.text)
        if t.kind == "id":
            return 0     # an identifier that is not a macro counts as 0, as in C
        raise ValueError(f"unexpected {t.text}")


class Preprocessor:
    """Runs the directives of one C file: #if, #ifdef, #ifndef, #elif, #else, #endif, #define, #undef and
    #include "..." (looked up next to the file, then in include/). It returns the tokens of the code that is compiled,
    with macros expanded. System headers (#include <...>) are not read: the parser knows the few names that game files
    use from them."""

    def __init__(self, include_dir: Path, defines: tuple[str, ...], read_text: Callable[[Path], str]):
        self.include_dir = include_dir
        self.read_text = read_text
        self.base = {d: Macro(None, False, [Tok("num", "1", 0)]) for d in defines}
        # Headers that a file includes before any #define or #undef of its own: the tokens each gives and the macros
        # after it, kept for the next file, so that common.h is read once and not once per file. The key is (header,
        # the headers the file included before it), which settles the macros the header is read with.
        self.cache: dict[tuple[str, tuple[str, ...]], tuple[list[Tok], dict[str, Macro]]] = {}
        self.macros: dict[str, Macro] = {}
        self.pristine = True             # the file itself has not run a #define or #undef yet
        self.depth = 0                   # how many #include levels deep the reader is
        self.included: list[str] = []    # the headers the file itself has included so far
        self.ranges: list[tuple[str, int, int, tuple[str, tuple[str, ...]] | None]] = []

    def run(self, path: Path, rel: str) -> tuple[list[Tok], list[tuple[str, int, int, tuple | None]]]:
        """(tokens, includes). includes are the headers the file itself includes, as (header, index of its first
        token, index after its last, cache key). The key is None when the header was read after a #define or #undef
        of the file's own, so that what it declares may differ from file to file."""
        self.macros = dict(self.base)
        self.pristine = True
        self.depth = 0
        self.included = []
        self.ranges = []
        out: list[Tok] = []
        self._file(path, rel, out, set())
        return out, self.ranges

    def _file(self, path: Path, rel: str, out: list[Tok], guard: set[str]) -> None:
        """Adds to `out` the compiled tokens of one file (the C file or a header). `guard` holds the headers being
        read already, so that a header that includes itself does not loop."""
        toks = lex(self.read_text(path))
        stack: list[list[bool]] = []   # per open #if: [is the code around it compiled, was one of its branches taken]
        active = True
        pending: list[Tok] = []
        line_toks: list[Tok] = []

        def flush() -> None:
            if pending:
                out.extend(self.expand(pending, frozenset()))
                pending.clear()

        for t in toks:
            if t.kind != "nl":
                line_toks.append(t)
                continue
            if not line_toks:
                continue
            ln, line_toks = line_toks, []
            if ln[0].text == "#" and ln[0].kind == "p":
                d = ln[1].text if len(ln) > 1 else ""
                rest = ln[2:]
                where = f"{rel}:{ln[0].line}"
                if d in ("elif", "else", "endif") and not stack:
                    raise InputError(f"{where}: #{d} without #if")
                if d in ("if", "ifdef", "ifndef"):
                    if not active:
                        stack.append([False, True])
                        continue
                    if d == "ifdef":
                        cond = bool(rest) and rest[0].text in self.macros
                    elif d == "ifndef":
                        cond = not (bool(rest) and rest[0].text in self.macros)
                    else:
                        cond = self.eval_if(rest, where)
                    stack.append([active, cond])
                    active = cond
                elif d == "elif":
                    parent, taken = stack[-1]
                    cond = parent and not taken and self.eval_if(rest, where)
                    stack[-1][1] = taken or cond
                    active = cond
                elif d == "else":
                    parent, taken = stack[-1]
                    active = parent and not taken
                    stack[-1][1] = True
                elif d == "endif":
                    parent, _ = stack.pop()
                    active = parent
                elif not active:
                    continue
                elif d == "define" and rest:
                    flush()
                    self.pristine = False
                    name = rest[0].text
                    if len(rest) > 1 and rest[1].text == "(" and rest[1].pos == rest[0].pos + len(name):
                        j = 2
                        params: list[str] = []
                        variadic = False
                        while j < len(rest) and rest[j].text != ")":
                            if rest[j].text == "...":
                                variadic = True
                            elif rest[j].kind == "id":
                                params.append(rest[j].text)
                            j += 1
                        self.macros[name] = Macro(params, variadic, rest[j + 1:])
                    else:
                        self.macros[name] = Macro(None, False, rest[1:])
                elif d == "undef" and rest:
                    flush()
                    self.pristine = False
                    self.macros.pop(rest[0].text, None)
                elif d == "include" and rest and rest[0].kind == "str":
                    flush()
                    inc = rest[0].text[1:-1]
                    for cand in (path.parent / inc, self.include_dir / inc):
                        if cand.exists():
                            self._include(cand, f"include/{inc}" if cand.parent == self.include_dir else inc,
                                          out, guard)
                            break
                    else:
                        raise InputError(f"{where}: #include \"{inc}\" not found")
                # #include <...>, #pragma, #error and #line change nothing that matters here
                continue
            if active:
                pending.extend(ln)
        flush()

    def _include(self, path: Path, rel: str, out: list[Tok], guard: set[str]) -> None:
        """An #include "...": the header's tokens, from the cache when it holds them."""
        if rel in guard:
            return
        start = len(out)
        was_pristine = self.pristine
        key = (rel, tuple(self.included)) if was_pristine and self.depth == 0 else None
        if key is not None and key in self.cache:
            toks, macros = self.cache[key]
            out.extend(toks)
            self.macros = dict(macros)
        else:
            self.depth += 1
            self._file(path, rel, out, guard | {rel})
            self.depth -= 1
            if key is not None:
                self.cache[key] = (out[start:], dict(self.macros))
        # A header's own #defines do not count against the file: the key records which headers ran before.
        self.pristine = was_pristine
        if self.depth == 0:
            self.included.append(rel)
            self.ranges.append((rel, start, len(out), key))

    # -- macros -------------------------------------------------------------------------------------------------------

    def expand(self, toks: list[Tok], off: frozenset[str]) -> list[Tok]:
        """The tokens with macros expanded. `off` holds the macros being expanded already, which C does not expand
        again inside themselves."""
        out: list[Tok] = []
        i = 0
        n = len(toks)
        while i < n:
            t = toks[i]
            m = self.macros.get(t.text) if t.kind == "id" and t.text not in off else None
            if m is None:
                out.append(t)
                i += 1
                continue
            if m.params is None:
                body = [Tok(b.kind, b.text, t.line, b.pos) for b in m.body]
                out.extend(self.expand(body, off | {t.text}))
                i += 1
                continue
            if i + 1 >= n or toks[i + 1].text != "(":
                out.append(t)     # a function-like macro's name without arguments is just a name
                i += 1
                continue
            args, j = self._args(toks, i + 1)
            if args is None:
                out.append(t)
                i += 1
                continue
            body = self._substitute(m, args, t.line, off)
            out.extend(self.expand(body, off | {t.text}))
            i = j
        return out

    @staticmethod
    def _args(toks: list[Tok], i: int) -> tuple[list[list[Tok]] | None, int]:
        """The arguments of a macro call whose '(' is at toks[i], and the index after its ')'."""
        depth = 0
        args: list[list[Tok]] = [[]]
        for j in range(i, len(toks)):
            x = toks[j].text
            if toks[j].kind == "p" and x in "([{":
                depth += 1
                if depth == 1:
                    continue
            elif toks[j].kind == "p" and x in ")]}":
                depth -= 1
                if depth == 0:
                    return (args if args != [[]] else []), j + 1
            elif x == "," and depth == 1:
                args.append([])
                continue
            args[-1].append(toks[j])
        return None, len(toks)

    def _substitute(self, m: Macro, args: list[list[Tok]], line: int, off: frozenset[str]) -> list[Tok]:
        """A function-like macro's body with its parameters replaced by the arguments, and # and ## applied."""
        names = list(m.params or [])
        if m.variadic:
            names.append("__VA_ARGS__")
            if len(args) > len(m.params or []):
                head, tail = args[:len(m.params or [])], args[len(m.params or []):]
                joined: list[Tok] = []
                for k, a in enumerate(tail):
                    if k:
                        joined.append(Tok("p", ",", line))
                    joined.extend(a)
                args = head + [joined]
        amap = {p: (args[k] if k < len(args) else []) for k, p in enumerate(names)}
        body = m.body
        out: list[Tok] = []
        k = 0
        while k < len(body):
            b = body[k]
            if b.text == "#" and k + 1 < len(body) and body[k + 1].text in amap:   # #param: the argument as a string
                out.append(Tok("str", '"' + " ".join(a.text for a in amap[body[k + 1].text]) + '"', line))
                k += 2
                continue
            if b.kind == "id" and b.text in amap:
                pasted = (k + 1 < len(body) and body[k + 1].text == "##") or (k > 0 and body[k - 1].text == "##")
                raw = amap[b.text]
                out.extend(Tok(a.kind, a.text, line, a.pos) for a in (raw if pasted else self.expand(raw, off)))
            else:
                out.append(Tok(b.kind, b.text, line, b.pos))
            k += 1
        # token pasting: a ## b becomes one token
        k = 0
        res: list[Tok] = []
        while k < len(out):
            if out[k].text == "##" and res and k + 1 < len(out):
                left = res.pop()
                glued = left.text + out[k + 1].text
                res.extend(Tok(x.kind, x.text, line) for x in lex(glued)[:-1])
                k += 2
                continue
            res.append(out[k])
            k += 1
        return res

    def eval_if(self, toks: list[Tok], where: str) -> bool:
        """The condition of an #if or #elif line: defined(X) and defined X become 1 or 0, then the macros are
        expanded and the expression is evaluated as C would."""
        try:
            parts: list[Tok] = []
            i = 0
            while i < len(toks):
                t = toks[i]
                if t.text == "defined":
                    j = i + 1
                    if j < len(toks) and toks[j].text == "(":
                        name, i = toks[j + 1].text, j + 3
                    else:
                        name, i = toks[j].text, j + 1
                    parts.append(Tok("num", "1" if name in self.macros else "0", t.line))
                    continue
                parts.append(t)
                i += 1
            return bool(_IfExpression(self.expand(parts, frozenset())).value())
        except (ValueError, IndexError, ZeroDivisionError) as exc:
            raise InputError(f"{where}: cannot evaluate #if {' '.join(t.text for t in toks)}: {exc}") from None


# Names of C and of GCC that are never a global of the game.
KEYWORDS = frozenset("""
auto break case char const continue default do double else enum extern float for goto if inline int long register
restrict return short signed sizeof static struct switch typedef union unsigned void volatile while _Alignas _Alignof
_Atomic _Bool _Complex _Generic _Imaginary _Noreturn _Static_assert _Thread_local __attribute__ __attribute __asm__
__asm asm __inline__ __inline __volatile__ __volatile __const __const__ __restrict __restrict__ __signed__ __signed
__extension__ __typeof__ __typeof typeof __alignof__ __alignof __label__ __real__ __imag__ __int128 __func__
__FUNCTION__ __PRETTY_FUNCTION__ offsetof
""".split())
STORAGE = frozenset({"typedef", "extern", "static", "auto", "register", "_Thread_local"})
QUALIFIERS = frozenset({"const", "volatile", "restrict", "_Atomic", "__const", "__const__", "__restrict",
                        "__restrict__", "__volatile__", "__volatile", "inline", "__inline__", "__inline", "_Noreturn"})
BASIC_TYPES = frozenset({"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "_Bool",
                         "_Complex", "__signed__", "__signed", "__int128", "__builtin_va_list"})
ATTRIBUTES = frozenset({"__attribute__", "__attribute"})
TYPEOF = frozenset({"__typeof__", "__typeof", "typeof"})
ASM = frozenset({"asm", "__asm__", "__asm"})
# Types that game files get from <stddef.h> and <stdint.h>, which port.h includes under TARGET_PC.
SYSTEM_TYPES = frozenset({"size_t", "ptrdiff_t", "wchar_t", "max_align_t", "intptr_t", "uintptr_t", "intmax_t",
                          "uintmax_t"})
_SYSTEM_INT = re.compile(r"u?int(_least|_fast)?(8|16|32|64)_t$")


@dataclass
class Func:
    name: str
    line: int
    static: bool
    refs: list[tuple[str, int]] = field(default_factory=list)   # the global names it uses, with their lines
    alias_of: str | None = None                                  # __attribute__((alias("..."))): the real function


@dataclass
class Unit:
    """What one C file defines and uses."""
    rel: str
    funcs: dict[str, Func] = field(default_factory=dict)
    vars: dict[str, tuple[int, bool]] = field(default_factory=dict)   # file-scope definitions: name -> (line, static)
    file_refs: list[tuple[str, int]] = field(default_factory=list)    # names used outside functions (initialisers)
    externs: set[str] = field(default_factory=set)                   # declared here, defined elsewhere
    extern_objects: set[str] = field(default_factory=set)            # those of them declared as a variable


@dataclass
class Spec:
    storage: set[str]
    typedef: bool
    typed: bool


@dataclass
class Decl:
    name: str | None
    line: int
    is_func: bool
    params: list[str | None] | None


class Parser:
    """Walks the expanded tokens of one file: the declarations at file scope and, inside each function body, every
    identifier, sorted into what the function declares (locals, parameters, labels) and what it uses."""

    def __init__(self, toks: list[Tok], typedefs: set[str], enums: set[str]):
        # T: the tokens, with a few 'eof' tokens after the end so that looking ahead never runs off the list
        self.T = toks + [Tok("eof", "", toks[-1].line if toks else 0)] * 8
        self.n = len(toks)
        self.typedefs = typedefs
        self.enums = enums

    # -- helpers ------------------------------------------------------------------------------------------------------

    def close(self, i: int) -> int:
        """The index just past the bracket that closes the one at T[i]."""
        depth = 0
        T = self.T
        for j in range(i, self.n):
            if T[j].kind == "p":
                x = T[j].text
                if x in "([{":
                    depth += 1
                elif x in ")]}":
                    depth -= 1
                    if depth == 0:
                        return j + 1
        return self.n

    def is_type_name(self, x: str) -> bool:
        return x in self.typedefs or x in SYSTEM_TYPES or bool(_SYSTEM_INT.match(x))

    def skip_attributes(self, i: int, aliases: list[str] | None = None) -> int:
        """The index after any __attribute__((...)) or asm(...) at T[i]; collects alias("name") into `aliases`."""
        T = self.T
        while T[i].text in ATTRIBUTES or T[i].text in ASM:
            j = i + 1
            while T[j].text in ("volatile", "__volatile__", "goto", "inline"):
                j += 1
            if T[j].text != "(":
                return j
            end = self.close(j)
            if aliases is not None and T[i].text in ATTRIBUTES:
                for k in range(j, end):
                    if T[k].text == "alias" and T[k + 1].text == "(" and T[k + 2].kind == "str":
                        aliases.append(T[k + 2].text[1:-1])
            i = end
        return i

    # -- declarations -------------------------------------------------------------------------------------------------

    def specifiers(self, i: int) -> tuple[int, Spec]:
        """The declaration specifiers at T[i] (storage class, qualifiers, the type), and the index after them."""
        T = self.T
        spec = Spec(set(), False, False)
        while True:
            t = T[i]
            x = t.text
            if t.kind != "id":
                return i, spec
            if x in STORAGE:
                spec.storage.add(x)
                spec.typedef |= x == "typedef"
                i += 1
            elif x in QUALIFIERS or x == "__extension__":
                i += 1
            elif x in BASIC_TYPES:
                spec.typed = True
                i += 1
            elif x in ("struct", "union", "enum"):
                i = self.skip_attributes(i + 1)
                if T[i].kind == "id":
                    i += 1
                i = self.skip_attributes(i)
                if T[i].text == "{":
                    end = self.close(i)
                    self.collect_enums(i, end, x == "enum")
                    i = end
                spec.typed = True
            elif x in ATTRIBUTES:
                i = self.skip_attributes(i)
            elif x in TYPEOF or x == "_Alignas":
                i = self.close(i + 1) if T[i + 1].text == "(" else i + 1
                spec.typed = True
            elif not spec.typed and self.is_type_name(x):
                spec.typed = True
                i += 1
            else:
                return i, spec

    def collect_enums(self, i: int, end: int, is_enum: bool) -> None:
        """The enumerators of an enum body (and of enums declared inside a struct body)."""
        T = self.T
        if is_enum:
            expect = True
            depth = 0
            for k in range(i + 1, end - 1):
                x = T[k].text
                if x in ("(", "[", "{"):
                    depth += 1
                elif x in (")", "]", "}"):
                    depth -= 1
                elif x == "," and depth == 0:
                    expect = True
                elif expect and T[k].kind == "id":
                    self.enums.add(x)
                    expect = False
            return
        for k in range(i + 1, end - 1):
            if T[k].text == "enum":
                j = k + 1
                if T[j].kind == "id":
                    j += 1
                if T[j].text == "{":
                    self.collect_enums(j, self.close(j), True)

    def nested_declarator(self, i: int) -> bool:
        """At '(' in a declarator: whether it opens a declarator in brackets such as (*fp), not a parameter list."""
        T = self.T
        x = T[i + 1]
        if x.text in ("*", "^", "(") or x.text in ATTRIBUTES:
            return True
        return x.kind == "id" and x.text not in KEYWORDS and not self.is_type_name(x.text) and \
            x.text not in BASIC_TYPES and x.text not in QUALIFIERS and x.text not in STORAGE

    def declarator(self, i: int, refs: list, locals_: set[str]) -> tuple[int, Decl]:
        """One declarator at T[i] (the name with its pointers, arrays and parameters); array sizes count as uses."""
        T = self.T
        while T[i].text == "*" or T[i].text in QUALIFIERS or T[i].text in ATTRIBUTES:
            i = self.skip_attributes(i) if T[i].text in ATTRIBUTES else i + 1
        d = Decl(None, T[i].line, False, None)
        nested = False
        inner_func = False
        if T[i].text == "(" and self.nested_declarator(i):
            nested = True
            i, inner = self.declarator(i + 1, refs, locals_)
            i = self.skip_attributes(i)
            if T[i].text == ")":
                i += 1
            d.name, d.line, d.params, inner_func = inner.name, inner.line, inner.params, inner.is_func
        elif T[i].kind == "id" and T[i].text not in KEYWORDS:
            d.name, d.line = T[i].text, T[i].line
            i += 1
        first = True
        while T[i].text in ("[", "("):
            end = self.close(i)
            if T[i].text == "[":
                self.expression(i + 1, end - 1, refs, locals_)
            else:
                params = self.parameters(i + 1, end - 1)
                if not nested and first:
                    d.is_func, d.params = True, params
            i = end
            first = False
        if nested:
            d.is_func = inner_func
        return i, d

    def parameters(self, i: int, end: int) -> list[str | None]:
        """The names of the parameters between T[i] and T[end] (None for one without a name)."""
        T = self.T
        names: list[str | None] = []
        k = i
        while k < end:
            # one parameter: up to the next comma outside brackets
            j = k
            depth = 0
            while j < end:
                x = T[j].text
                if x in ("(", "[", "{"):
                    depth += 1
                elif x in (")", "]", "}"):
                    depth -= 1
                elif x == "," and depth == 0:
                    break
                j += 1
            if not (j == k + 1 and T[k].text in ("void", "...")):
                p, spec = self.specifiers(k)
                if not spec.typed and T[p].kind == "id" and T[p].text not in KEYWORDS:
                    names.append(T[p].text)   # an old-style list of names, or an implicit int
                else:
                    _, d = self.declarator(p, [], set())
                    names.append(d.name)
            k = j + 1
        return names

    def initialiser_end(self, i: int) -> int:
        """The index of the ',' or ';' that ends the initialiser starting at T[i]."""
        T = self.T
        depth = 0
        while i < self.n:
            x = T[i].text
            if T[i].kind == "p":
                if x in "([{":
                    depth += 1
                elif x in ")]}":
                    if depth == 0:
                        return i
                    depth -= 1
                elif x in (",", ";") and depth == 0:
                    return i
            i += 1
        return i

    def declaration(self, i: int, scope: str, unit: Unit | None, locals_: set[str], refs: list) -> int:
        """One declaration (or, at file scope, a function definition) starting at T[i]. Returns the index after it.
        scope is "file", "block" (inside a function) or "params" (old-style parameter declarations)."""
        T = self.T
        start = i
        i, spec = self.specifiers(i)
        while True:
            if T[i].text == ";":
                return i + 1
            i, d = self.declarator(i, refs, locals_)
            aliases: list[str] = []
            i = self.skip_attributes(i, aliases)
            if scope == "file" and d.is_func and d.name and not spec.typedef:
                if T[i].text == "{" or (T[i].kind == "id" and T[i].text not in ATTRIBUTES):
                    # a definition (old-style parameter declarations may come before the body)
                    params = set(p for p in (d.params or []) if p)
                    while T[i].text != "{" and i < self.n:
                        if T[i].text == ";":
                            i += 1
                            continue
                        i = self.declaration(i, "params", None, params, [])
                    f = Func(d.name, d.line, "static" in spec.storage)
                    i = self.body(i, params, f.refs)
                    if unit is not None:
                        unit.funcs[d.name] = f
                    return i
            if d.name:
                if spec.typedef:
                    self.typedefs.add(d.name)
                elif aliases and unit is not None:
                    f = Func(d.name, d.line, "static" in spec.storage, [(aliases[0], d.line)], aliases[0])
                    unit.funcs[d.name] = f
                elif d.is_func or "extern" in spec.storage:
                    if unit is not None:
                        unit.externs.add(d.name)
                        if not d.is_func:
                            unit.extern_objects.add(d.name)
                    locals_.discard(d.name)
                elif scope == "file":
                    if unit is not None:
                        unit.vars[d.name] = (d.line, "static" in spec.storage)
                elif scope in ("block", "params"):
                    locals_.add(d.name)
            if T[i].text == "=":
                end = self.initialiser_end(i + 1)
                self.expression(i + 1, end, refs, locals_)
                i = end
            if T[i].text == ",":
                i += 1
                continue
            if T[i].text == ";":
                return i + 1
            # something this reader does not understand: skip to the end of the statement
            while i < self.n and T[i].text not in (";", "}"):
                i = self.close(i) if T[i].text in ("(", "[", "{") else i + 1
            return max(i + 1, start + 1)

    def starts_declaration(self, i: int, locals_: set[str]) -> bool:
        """Whether a statement starting at T[i] is a declaration (a type name used as a variable is not)."""
        T = self.T
        x = T[i].text
        if T[i].kind != "id":
            return False
        if x in STORAGE or x in QUALIFIERS or x in BASIC_TYPES or x in ("struct", "union", "enum", "__extension__",
                                                                        "_Alignas") or x in TYPEOF:
            return True
        if x in ATTRIBUTES:
            return True
        if self.is_type_name(x) and x not in locals_:
            return T[i + 1].text not in ("=", ".", "->", "[", "++", "--", "+=", "-=", "|=", "&=", ")", ",", ";")
        return False

    # -- statements and expressions -----------------------------------------------------------------------------------

    def body(self, i: int, locals_: set[str], refs: list) -> int:
        """A function body starting at '{'. Returns the index after its '}'."""
        T = self.T
        end = self.close(i)
        j = i + 1
        stmt = True     # at the start of a statement, where a declaration or a label can begin
        while j < end - 1:
            t = T[j]
            x = t.text
            if t.kind == "p":
                if x in ("{", "}", ";", ":"):
                    stmt = True
                    j += 1
                    continue
                if x in (".", "->"):
                    j += 2 if T[j + 1].kind == "id" else 1    # a field name, never a global
                    stmt = False
                    continue
                stmt = False
                j += 1
                continue
            if t.kind != "id":
                stmt = False
                j += 1
                continue
            if stmt:
                if x == "_Static_assert":
                    k = self.close(j + 1)
                    self.expression(j + 2, k - 1, refs, locals_)
                    j = k
                    continue
                if self.starts_declaration(j, locals_):
                    j = self.declaration(j, "block", None, locals_, refs)
                    continue
                if T[j + 1].text == ":" and x not in KEYWORDS:   # a label
                    j += 2
                    continue
            stmt = False
            if x == "goto":
                j += 2
                continue
            if x == "for" and T[j + 1].text == "(":
                if self.starts_declaration(j + 2, locals_):
                    j = self.declaration(j + 2, "block", None, locals_, refs)
                else:
                    j += 2
                continue
            j = self.identifier(j, refs, locals_)
        return end

    def expression(self, i: int, end: int, refs: list, locals_: set[str]) -> None:
        T = self.T
        while i < end:
            t = T[i]
            if t.kind == "id":
                i = self.identifier(i, refs, locals_)
            elif t.text in (".", "->") and T[i + 1].kind == "id":
                i += 2
            else:
                i += 1

    def identifier(self, j: int, refs: list, locals_: set[str]) -> int:
        """Sorts the identifier at T[j] in an expression and records it in refs when it names a global."""
        T = self.T
        x = T[j].text
        if x in ("offsetof", "__builtin_offsetof") or x in TYPEOF or x in ("_Alignof", "__alignof__", "__alignof"):
            return self.close(j + 1) if T[j + 1].text == "(" else j + 1
        if x in ATTRIBUTES:
            return self.skip_attributes(j)
        if x in ("struct", "union", "enum"):
            k = j + 1
            if T[k].kind == "id":
                k += 1
            if T[k].text == "{":
                e = self.close(k)
                self.collect_enums(k, e, x == "enum")
                return e
            return k
        if x in KEYWORDS or x in STORAGE or x in QUALIFIERS or x in BASIC_TYPES or x.startswith("__builtin_"):
            return j + 1
        if x in locals_ or x in self.enums or self.is_type_name(x):
            return j + 1
        refs.append((x, T[j].line))
        return j + 1

    def unit(self, rel: str, start: int = 0, stop: int | None = None) -> Unit:
        """What the tokens T[start:stop] define and use, read as file scope."""
        u = Unit(rel)
        T = self.T
        i = start
        stop = self.n if stop is None else stop
        while i < stop:
            x = T[i].text
            if x == ";":
                i += 1
            elif x == "_Static_assert":
                k = self.close(i + 1)
                self.expression(i + 2, k - 1, u.file_refs, set())
                i = k
            elif x in ASM:
                i = self.skip_attributes(i)
            else:
                i = self.declaration(i, "file", u, set(), u.file_refs)
        return u


# =====================================================================================================================
# The decompilation: its functions, symbols and data, and its C files read as above.
# =====================================================================================================================

# The headers whose declarations stand for names the port provides or declares for the PC: port.h (the port's own
# functions) and port_decls.h (the PC declarations, among them names that only the PC has). port.h comes first.
PORT_HEADERS = ("include/port.h", "include/port_decls.h")

# The table "The functions" in docs/sdk_functions.md: its header, and the ten values its "library" column may hold
# (the table's format, set when the table was made; "?" is for a function whose library is not known). The page uses
# eight of them today: no row has "audio manager" or "?".
SDK_TABLE_HEADER = ("VRAM", "name", "SDK name", "library", "source", "kind", "evidence")
SDK_LIBRARIES = ("libultra", "libultra (gu)", "libultra (sched)", "libultra (libc)", "libmus", "n_audio", "libaudio",
                 "audio manager", "KMC", "?")


@dataclass
class Target:
    # What a name turned out to be:
    #   local (defined in the same file), func (a C function), alias (another name of one: a build.json symbol at the
    #   function's address), cdata (a variable a C file defines), data, rom (a ROM address), main-code-area (inside the
    #   main program's code, not where a function starts), port (declared by port.h or port_decls.h and nothing else),
    #   inline (a static inline helper of a header), own-code (a name of the file's own overlay for an address inside
    #   that overlay's code), and two kinds that are errors: outside (a function or variable of an overlay that the
    #   file cannot see) and code-middle (an address inside overlay code where no function that the file can see
    #   starts: the name belongs to another overlay, which has something else there)
    kind: str
    file: str | None   # the C file that provides it, if any
    name: str          # the function or variable it stands for
    # More (file, function) pairs: an address name can stand for the function of each overlay that may be loaded at
    # that address. Empty in a set with one overlay.
    others: tuple[tuple[str, str], ...] = ()
    note: str = ""     # for the two error kinds: what lies there


@dataclass
class Word:
    """One 32-bit word of data that may hold an address."""
    addr: int
    where: str               # for messages: "asm/data/41170.data.s:34249" or "assets/ovl4_data.bin +0x1C"
    name: str | None         # the symbol the word is written with in asm/data (".word func_80029CD0"), if any
    value: int | None        # its value, when it is written as a number or read from an overlay's bytes
    load_address: bool = False   # a word of the overlay table (OVERLAY_TABLE_LABELS): not followed


@dataclass
class Region:
    """One block of data that the ROM fills: the main program's data, or one overlay's. Its labels cut it into pieces:
    a name reaches the words from its own address up to the next label."""
    what: str                # "the main program's data", "overlay 4's data"
    area: str                # whose view of memory its words are read with: "main" or "overlay 4"
    base: int
    end: int
    cuts: list[int] = field(default_factory=list)            # the addresses of its labels, sorted
    labels: dict[int, str] = field(default_factory=dict)     # address -> label
    words: list[Word] = field(default_factory=list)          # sorted by address
    addrs: list[int] = field(default_factory=list)           # the words' addresses, for bisect

    def piece(self, addr: int) -> tuple[int, int, str | None]:
        """The piece that holds addr: (where it starts, where it ends, its label). Before the first label the piece
        has no label."""
        i = bisect.bisect_right(self.cuts, addr) - 1
        end = self.cuts[i + 1] if i + 1 < len(self.cuts) else self.end
        return (self.cuts[i], end, self.labels[self.cuts[i]]) if i >= 0 else (self.base, end, None)

    def words_in(self, lo: int, hi: int) -> list[Word]:
        return self.words[bisect.bisect_left(self.addrs, lo):bisect.bisect_left(self.addrs, hi)]


@dataclass
class Reach:
    """What the data at one address leads to, also through other data that it points at."""
    funcs: list[tuple[str, str, str, int]] = field(default_factory=list)   # (function, its file, where, word address)
    unresolved: list[tuple[str, str]] = field(default_factory=list)       # (name, where): a name nothing defines
    outside: list[tuple[str, str, str]] = field(default_factory=list)     # (name, where, why): another overlay's


class Decomp:
    """The decompilation's files that the tool reads, and what they say about functions, symbols and data."""

    def __init__(self, root: Path, overlays: tuple[int, ...] = ()):
        self.root = root
        self.overlays = tuple(overlays)             # the overlays the set's program has (SET_OVERLAYS)
        self.stand_ins: set[str] = set()            # the set's STAND_INS (find_files sets them)
        self.errors: list[str] = []                 # problems with the inputs, each an error line (exit status 2)
        self.files_read: set[Path] = set()          # every file read, so that --self-test can copy exactly these
        try:
            self.build = json.loads(self.read_text(root / "build.json"))
        except FileNotFoundError:
            raise InputError(f"{root}: no build.json (pass --decomp with the decompilation's folder)") from None
        except ValueError as exc:
            raise InputError(f"{self.rel(root / 'build.json')}: not valid JSON ({exc})") from None
        self.seg = {s["name"]: s for s in self.build["segments"]}
        self.func_src: dict[str, str] = {}
        self.func_seg: dict[str, str] = {}
        self.func_vram: dict[str, int] = {}
        self.at_vram: dict[int, list[str]] = defaultdict(list)
        for fn in self.build["functions"]:
            src = fn.get("c") or f"src/{fn['seg']}/{fn['name']}.c"
            self.func_src[fn["name"]] = src
            self.func_seg[fn["name"]] = fn["seg"]
            self.func_vram[fn["name"]] = fn["vram"]
            self.at_vram[fn["vram"]].append(fn["name"])
        self.file_seg: dict[str, str] = {}
        self.names_in_file: dict[str, list[str]] = defaultdict(list)
        for name, src in self.func_src.items():
            self.file_seg.setdefault(src, self.func_seg[name])
            self.names_in_file[src].append(name)
        self._class: dict[str, str] = {}
        self.symbols: dict[str, int] = dict(self.build["symbols"])
        self._read_segments()
        self.game_ld_note = self._check_game_ld(root / "build" / "game.ld")
        self._read_sdk_table()
        self._check_choices()
        self.regions: list[Region] = []
        self.table_words: list[Word] = []           # the overlay table's words that are not followed
        self._reach: dict[tuple[int, str], Reach] = {}
        self.replaced_words: set[int] | None = None   # reached_from_replaced(), once computed
        self.main_views: dict[str, tuple[int, ...]] = dict(MAIN_VIEWS)   # --main-view changes it for --self-test
        self.entry_calls = dict(OVERLAY_ENTRY_CALLS)                     # --drop-entry-call changes it, likewise
        self._read_asm_data()
        self._read_overlay_rows()

    def read_text(self, path: Path, errors: str = "strict") -> str:
        """A text file (UTF-8) of the decompilation; notes it in files_read."""
        self.files_read.add(Path(os.path.abspath(path)))
        return path.read_text(encoding="utf-8", errors=errors)

    def read_bytes(self, path: Path) -> bytes:
        self.files_read.add(Path(os.path.abspath(path)))
        return path.read_bytes()

    def rel(self, path: Path) -> str:
        """A path as the messages show it: relative to the decompilation when it lies inside."""
        try:
            return path.relative_to(self.root).as_posix()
        except ValueError:
            return str(path)

    # -- segments, areas and classes ----------------------------------------------------------------------------------

    def _read_segments(self) -> None:
        """Where build.json puts the main program and each overlay: nothing about them is written into this tool."""
        # the code ranges of the main program and of each overlay (the main program's data follows its code)
        self.text: dict[str, tuple[int, int]] = {}
        self.ovl_code: dict[int, tuple[int, int]] = {}                 # overlay -> its code's (start, end)
        self.ovl_data: dict[int, list[dict]] = defaultdict(list)       # overlay -> its data segments of build.json
        for s in self.build["segments"]:
            ov = s.get("overlay")
            if s["kind"] == "code":
                end = s["vram"] + s["end"] - s["start"]
                data = [p["vram"] for p in s.get("pieces", []) if "/data/" in p["obj"]]
                self.text[s["name"]] = (s["vram"], min(data + [end]))
                if ov is not None:
                    if ov in self.ovl_code:
                        raise InputError(f"build.json: overlay {ov} has two code segments, which this tool does not "
                                         "expect")
                    self.ovl_code[ov] = self.text[s["name"]]
            elif ov is not None and s.get("incbin") and "vram" in s:
                self.ovl_data[ov].append(s)
        if "main" not in self.seg or not self.seg["main"].get("pieces"):
            raise InputError("build.json: no segment 'main' with its data, which this tool expects")
        for ov in self.overlays:
            if ov not in self.ovl_code:
                raise InputError(f"SET_OVERLAYS names overlay {ov}, which build.json does not have (its overlays: "
                                 f"{sorted(self.ovl_code)})")
        # all the memory an overlay fills from the ROM: from its code's start to its data's end. Its BSS follows.
        self.ovl_span = {ov: (lo, max([hi] + [s["vram"] + s["end"] - s["start"] for s in self.ovl_data[ov]]))
                         for ov, (lo, hi) in self.ovl_code.items()}
        # the lowest address an overlay is loaded at: names from there up are read as the using file sees memory
        self.ovl_lo = min([lo for lo, _ in self.ovl_span.values()] + [1 << 32])
        # the main program's data: from its first piece of data to its BSS (build.json's segment "main")
        main = self.seg["main"]
        self.main_data = (min(pc["vram"] for pc in main["pieces"]), main["bss_vram"])
        # where each overlay's functions start, sorted, to name the function an address lies in
        self.ovl_starts: dict[int, list[int]] = defaultdict(list)
        for name, v in self.func_vram.items():
            ov = self.overlay(self.func_seg[name])
            if ov is not None:
                self.ovl_starts[ov].append(v)
        for starts in self.ovl_starts.values():
            starts.sort()

    def overlay(self, seg: str) -> int | None:
        return self.seg[seg].get("overlay")

    def area(self, src: str) -> str:
        """Where a C file's code runs: "main" (the main program) or "overlay 4"."""
        seg = self.file_seg.get(src)
        if seg is None:
            return "?"
        ov = self.overlay(seg)
        return "main" if ov is None else f"overlay {ov}"

    def together(self, a: int, b: int) -> bool:
        """Whether two overlays can be in memory at the same time: the memory they fill from the ROM does not overlap.
        (Overlay 1 lies below overlays 2, 3 and 5; overlay 4 covers them all.)"""
        (alo, ahi), (blo, bhi) = self.ovl_span[a], self.ovl_span[b]
        return a != b and (ahi <= blo or bhi <= alo)

    def sees(self, area: str) -> tuple[int, ...]:
        """The overlays whose memory a file of `area` can see, its own first. The main program sees every overlay the
        set's program has, or those that MAIN_VIEWS gives a file ("main:1,4", a view of view()); an overlay sees itself
        and those of the set that can be loaded beside it."""
        if area == "main":
            return self.overlays
        if area.startswith("main:"):
            return tuple(int(x) for x in area[5:].split(",") if x)
        own = int(area.split()[1])
        return (own,) + tuple(m for m in self.overlays if self.together(own, m))

    def view(self, src: str) -> str:
        """The view of memory that a C file's names are read with: its area, but for a file of the main program that
        MAIN_VIEWS names, "main:" and the overlays of the set it sees there ("main:4")."""
        area = self.area(src)
        if area != "main" or src not in self.main_views:
            return area
        return "main:" + ",".join(str(ov) for ov in self.overlays if ov in self.main_views[src])

    @staticmethod
    def is_main(area: str) -> bool:
        """Whether an area or a view is the main program's."""
        return area == "main" or area.startswith("main:")

    def area_words(self, area: str) -> str:
        """An area or a view in the words of the messages."""
        if area == "main":
            return "the main program"
        if area.startswith("main:"):
            ovs = self.sees(area)
            return ("this file of the main program, which sees " +
                    ("only " + " and ".join(f"overlay {ov}" for ov in ovs) if ovs else "no overlay of this program")
                    + " (MAIN_VIEWS)")
        return area

    def in_memory(self, addr: int) -> list[int]:
        """The overlays whose memory (from their code's start to their BSS's end, the overlay table's row) holds addr,
        in the order of build.json's overlay numbers."""
        return [ov for ov, (lo, hi) in sorted(self.ovl_mem.items()) if lo <= addr < hi]

    def meanings(self, name: str, addr: int, area: str) -> list[int]:
        """The overlays of `area`'s view that give a meaning to a data name in the overlays' range: the file's own
        overlay when the address lies in its memory; else each other overlay of the view that has its code or data
        there (what the ROM fills differs from overlay to overlay), or its BSS when files of that overlay use the name.
        BSS that no file of its overlay names is plain memory, zeroed when the overlay is loaded: overlay 1 keeps
        variables in the BSS of overlays 2, 3 and 5 (D_801582C8), which none of them names, and so they are overlay
        1's whichever is loaded (inferred from the names alone: such an overlay may still reach the memory through
        another name)."""
        sees = self.sees(area)
        mem = self.in_memory(addr)
        if not self.is_main(area) and sees[0] in mem:
            return [sees[0]]
        users = self.users.get(name, set())
        return [ov for ov in sees if ov in mem and (addr < self.ovl_span[ov][1] or f"overlay {ov}" in users)]

    def slot_function(self, ov: int, addr: int) -> str | None:
        """The function of overlay `ov` that starts at addr, if any."""
        return next((n for n in self.at_vram.get(addr, ()) if self.overlay(self.func_seg[n]) == ov), None)

    def _read_overlay_rows(self) -> None:
        """The overlay table's rows (OVERLAY_TABLE_ROWS), from the words of the main program's data: each must agree
        with build.json's segments of its overlay, and gives where the overlay's BSS ends. Sets ovl_row (overlay ->
        its nine words), ovl_mem (overlay -> the start of its code and the end of its BSS) and entry (overlay -> the
        function at its load address)."""
        region = self.regions[0]
        by_addr = {w.addr: w for w in region.words}
        self.ovl_row: dict[int, list[int]] = {}
        self.ovl_mem: dict[int, tuple[int, int]] = {}
        self.entry: dict[int, str] = {}
        bad = [f"OVERLAY_TABLE_ROWS: overlay {ov} is not an overlay of build.json"
               for ov in sorted(set(OVERLAY_TABLE_ROWS) - set(self.ovl_code))]
        bad += [f"OVERLAY_TABLE_ROWS: build.json's overlay {ov} has no row"
                for ov in sorted(set(self.ovl_code) - set(OVERLAY_TABLE_ROWS))]
        for ov, label in sorted(OVERLAY_TABLE_ROWS.items()):
            if ov not in self.ovl_code:
                continue
            base = self.symbols.get(label)
            words = [by_addr.get(base + 4 * k) if base is not None else None for k in range(9)]
            values = [None if w is None else w.value if w.name is None else
                      self.func_vram.get(w.name, self.symbols.get(w.name)) for w in words]
            if base is None or None in values or region.piece(base)[2] not in OVERLAY_TABLE_LABELS \
                    or region.piece(base + 32)[2] not in OVERLAY_TABLE_LABELS:
                bad.append(f"OVERLAY_TABLE_ROWS: {label} is not a build.json symbol at nine .word lines of numbers or "
                           "symbols in the labels of OVERLAY_TABLE_LABELS")
                continue
            code = next(s for s in self.build["segments"] if s["kind"] == "code" and s.get("overlay") == ov)
            data = self.ovl_data[ov]
            want = {0: code["start"], 1: max([s["end"] for s in data] + [code["end"]]), 2: code["vram"],
                    3: code["vram"], 4: self.ovl_code[ov][1], 5: self.ovl_code[ov][1], 6: self.ovl_span[ov][1],
                    7: self.ovl_span[ov][1]}
            what = ("its ROM start", "its ROM end", "its load address", "its code's start", "its code's end",
                    "its data's start", "its data's end", "its BSS's start")
            wrong = [f"word {k} ({what[k]}) is 0x{values[k]:08X}, build.json gives 0x{v:08X}"
                     for k, v in want.items() if values[k] != v]
            if values[8] < values[7]:
                wrong.append(f"its BSS ends at 0x{values[8]:08X}, before it starts")
            if wrong:
                bad.append(f"the overlay table's row {label} for overlay {ov} does not agree with build.json: "
                           + "; ".join(wrong))
                continue
            self.ovl_row[ov] = values
            self.ovl_mem[ov] = (values[3], values[8])
            starts = [n for n in self.at_vram.get(values[2], ()) if self.overlay(self.func_seg[n]) == ov]
            if not starts:
                bad.append(f"no function of overlay {ov} starts at its load address 0x{values[2]:08X} ({label})")
                continue
            self.entry[ov] = starts[0]
        for name, roots in sorted(SETS.items()):
            bad += [f"SETS: the roots of the set {name!r} do not hold the entry {self.entry[ov]} of its overlay {ov}"
                    for ov in SET_OVERLAYS.get(name, ()) if ov in self.entry and self.entry[ov] not in roots]
        for (src, name), ovs in sorted(OVERLAY_ENTRY_CALLS.items()):
            addr = self.func_vram.get(name, self.symbols.get(name))
            if src not in self.file_seg:
                bad.append(f"OVERLAY_ENTRY_CALLS: {src} is not a C file of build.json")
            bad += [f"OVERLAY_ENTRY_CALLS: no function of overlay {ov} starts at {name} (in {src})"
                    for ov in ovs if addr is None or self.slot_function(ov, addr) is None]
        for src, ovs in sorted(MAIN_VIEWS.items()):
            if self.file_seg.get(src) is None or self.overlay(self.file_seg[src]) is not None:
                bad.append(f"MAIN_VIEWS: {src} is not a C file of the main program in build.json")
            bad += [f"MAIN_VIEWS: overlay {ov} (for {src}) is not an overlay of build.json"
                    for ov in ovs if ov not in self.ovl_code]
        if bad:
            raise InputError("the port's choices at the top of tools/port_filelist.py name things the decompilation "
                             "does not have, or the overlay table disagrees with build.json:\n    "
                             + "\n    ".join(bad))

    def file_class(self, src: str) -> str:
        """What the port does with a C file, by the functions it holds: "game" or "keep-SDK" (compiled), "drop-SDK"
        or "drop-game" (replaced by the port), or "outside" (a file of an overlay that the set's program does not
        have)."""
        if src not in self._class:
            self._class[src] = self._class_of(src)
        return self._class[src]

    def _class_of(self, src: str) -> str:
        ov = self.overlay(self.file_seg[src])
        if ov is not None and ov not in self.overlays:
            return "outside"
        kinds = set()
        for n in self.names_in_file[src]:
            if n in self.sdk_lib and n not in SDK_ROWS_THAT_ARE_GAME:
                lib = self.sdk_lib[n]
                kinds.add("keep-SDK" if lib in KEEP_SDK_LIBRARIES or n in KEEP_SDK_FUNCTIONS else "drop-SDK")
            elif n in REPLACED_GAME_FILES:
                kinds.add("drop-game")
            else:
                kinds.add("game")
        if len(kinds) != 1:
            raise InputError(f"{src}: holds functions of different kinds {sorted(kinds)}")
        return kinds.pop()

    def class_words(self, src: str) -> str:
        """A file's class in the words the output uses."""
        cls = self.file_class(src)
        if cls == "outside":
            return f"a file of {self.area(src)}, which this program does not have"
        return _CLASS_WORDS[cls]

    # -- inputs -------------------------------------------------------------------------------------------------------

    def _check_game_ld(self, path: Path) -> str:
        """build/game.ld is what the N64 linker reads, and build.py writes it from build.json. Checks that it agrees:
        every symbol it defines, and the address and segment of every C object it places. Returns the line for the
        summary."""
        if not path.exists():
            return f"{self.rel(path)} not found; symbols from build.json only"
        text = self.read_text(path)
        ld_syms = {m.group(1): int(m.group(2), 16)
                   for m in re.finditer(r"^([A-Za-z_][\w.]*) = 0x([0-9A-Fa-f]+);$", text, re.M)}
        problems = []
        for name in sorted(set(ld_syms) | set(self.symbols)):
            a, b = self.symbols.get(name), ld_syms.get(name)
            if a != b:
                problems.append(f"{name}: build.json {a if a is None else hex(a)}, "
                                f"game.ld {b if b is None else hex(b)}")
        # placements: ". = 0xOFF; build/src/<seg>/<name>.o(.text)" inside ".<seg> 0xVRAM". Overlays share addresses,
        # so a placement is checked in its own segment: the file must hold the function that build.json has in that
        # segment at that address.
        section = vram = None
        placed = 0
        src_at = defaultdict(set)
        for name, src in self.func_src.items():
            src_at[(self.func_seg[name], self.func_vram[name])].add(src)
        files_placed = set()
        for line in text.splitlines():
            m = re.match(r"\s*\.(\w+) 0x([0-9A-F]{8}) :", line)
            if m:
                section, vram = m.group(1), int(m.group(2), 16)
                continue
            m = re.match(r"\s*\. = 0x([0-9A-F]+); build/(src/\S+)\.o\(\.text\)", line)
            if m and vram is not None:
                placed += 1
                at = vram + int(m.group(1), 16)
                files_placed.add(m.group(2) + ".c")
                if m.group(2) + ".c" not in src_at.get((section, at), ()):
                    problems.append(f"game.ld places {m.group(2)}.c at {at:#x} in .{section}, where build.json has "
                                    f"{sorted(src_at.get((section, at), ())) or 'no function'}")
        problems += [f"game.ld places no object of {src}, which build.json names"
                     for src in sorted(set(self.func_src.values()) - files_placed)]
        if problems:
            self.errors.append(f"{self.rel(path)} does not match build.json ({plural(len(problems), 'difference')}; "
                               "build.py writes it from build.json, so it is out of date):\n    "
                               + "\n    ".join(problems[:20]))
        return f"{self.rel(path)}: {len(ld_syms)} symbols and {placed} C objects checked against build.json"

    def _read_sdk_table(self) -> None:
        """The Nintendo SDK functions of the main program: the table "The functions" in docs/sdk_functions.md. Every
        line of that section that starts a table row must be the header, the line under it, or a row this tool reads
        in full: a row it skipped, or a library it does not know, would quietly turn SDK code into game code or the
        other way round. For the same reason every line from the header to the first empty line or heading must be a
        row (one that lost its leading "|" is not skipped), and the rows must number SDK_TABLE_ROWS (one taken out
        is caught by that count only)."""
        path = self.root / "docs" / "sdk_functions.md"
        if not path.exists():
            raise InputError(f"{self.rel(path)}: not found")
        self.sdk_lib: dict[str, str] = {}
        section = None
        headers = rows = 0
        in_table = False                        # from the header line to the first empty line or heading
        for k, line in enumerate(self.read_text(path).splitlines(), 1):
            if line.startswith("## "):
                section = line[3:].strip()
                in_table = False
                continue
            where = f"docs/sdk_functions.md:{k}"
            if in_table and not line.strip():
                in_table = False
            elif in_table and not line.lstrip().startswith("|"):
                self.errors.append(f"{where}: a line inside the table 'The functions' that is not a row (a row starts "
                                   "with '|'), so the tool would skip a function's row")
                rows += 1
                continue
            if section != "The functions" or not line.lstrip().startswith("|"):
                continue
            cells = [c.strip() for c in line.strip()[1:].split("|")]
            if cells and cells[-1] == "":
                cells.pop()                     # after the closing "|"
            if cells == list(SDK_TABLE_HEADER):
                headers += 1
                in_table = True
                continue
            if cells and all(re.fullmatch(r":?-+:?", c) for c in cells):
                continue                        # the line under the header
            rows += 1
            m = re.match(r"\|\s*([0-9A-F]{8})\s*\|\s*`([^`]+)`\s*\|[^|]*\|\s*([^|]*?)\s*\|", line)
            if not m or len(cells) != len(SDK_TABLE_HEADER) or not line.startswith("|") \
                    or not re.fullmatch(r"`[^`]+`", cells[1]):
                self.errors.append(f"{where}: a row of the table 'The functions' that this tool cannot read (it "
                                   f"expects {len(SDK_TABLE_HEADER)} cells, the first an address of 8 upper-case hex "
                                   "digits and the second a name in backquotes, at the start of the line)")
                continue
            vram, name, lib = int(m.group(1), 16), m.group(2), m.group(3)
            if lib not in SDK_LIBRARIES:
                self.errors.append(f"{where}: {name} has the library {lib!r}, which is not one of the table's "
                                   f"values ({', '.join(SDK_LIBRARIES)})")
            if self.func_vram.get(name) != vram or self.func_seg.get(name) != "main":
                self.errors.append(f"docs/sdk_functions.md:{k}: {name} at {vram:08X} is not a function of the main "
                                   "program at that address in build.json")
            if name in self.sdk_lib:
                self.errors.append(f"docs/sdk_functions.md:{k}: {name} has a second row")
            self.sdk_lib[name] = lib
        if not self.sdk_lib:
            raise InputError(f"{self.rel(path)}: found no rows in its table 'The functions'")
        if headers != 1:
            self.errors.append(f"docs/sdk_functions.md: the section 'The functions' has {headers} header lines "
                               f"'| {' | '.join(SDK_TABLE_HEADER)} |', expected one")
        if rows != SDK_TABLE_ROWS:
            self.errors.append(f"docs/sdk_functions.md: the table 'The functions' has {rows} rows, and SDK_TABLE_ROWS "
                               f"at the top of tools/port_filelist.py says {SDK_TABLE_ROWS}: a row added or taken out "
                               "(change the number if that was meant)")

    def _check_choices(self) -> None:
        """Every name in the port's choices (the top of this file) must be one the decompilation has: a misspelt name
        would quietly change the list instead of stopping the tool."""
        bad = [] if "TARGET_PC" in PC_DEFINES else ["PC_DEFINES: it must hold TARGET_PC, which every PC block tests"]
        bad += [f"SET_OVERLAYS: no entry for the set {name!r} of SETS"
                for name in sorted(set(SETS) - set(SET_OVERLAYS))]
        bad += [f"SET_OVERLAYS: {name!r} is not a set of SETS" for name in sorted(set(SET_OVERLAYS) - set(SETS))]
        bad += [f"SET_OVERLAYS: overlay {ov!r} of the set {name!r} is not an overlay of build.json"
                for name, ovs in sorted(SET_OVERLAYS.items()) for ov in ovs if ov not in self.ovl_code]
        libraries = set(self.sdk_lib.values())
        bad += [f"KEEP_SDK_LIBRARIES: {x!r} is not in the library column of docs/sdk_functions.md's table"
                for x in sorted(KEEP_SDK_LIBRARIES - libraries)]
        bad += [f"{what}: {x!r} is not a row of docs/sdk_functions.md's table"
                for what, names in (("KEEP_SDK_FUNCTIONS", KEEP_SDK_FUNCTIONS),
                                    ("SDK_ROWS_THAT_ARE_GAME", SDK_ROWS_THAT_ARE_GAME))
                for x in sorted(names - set(self.sdk_lib))]
        for name in sorted(REPLACED_GAME_FILES):
            if self.func_seg.get(name) != "main":
                bad.append(f"REPLACED_GAME_FILES: {name!r} is not a function of the main program in build.json (the "
                           "keys are function names, not paths)")
            elif name in self.sdk_lib and name not in SDK_ROWS_THAT_ARE_GAME:
                bad.append(f"REPLACED_GAME_FILES: {name!r} is a row of docs/sdk_functions.md's table, so it is SDK "
                           "code, not the game's")
        if bad:
            raise InputError("the port's choices at the top of tools/port_filelist.py name things the decompilation "
                             "does not have:\n    " + "\n    ".join(bad))

    def _read_asm_data(self) -> None:
        """The labels of the main program's data and BSS (asm/data/*.s), and the words of its data that may hold an
        address: every ".word" line, with its own address from the comment in front of it."""
        self.asm_labels: dict[str, str] = {}
        self.label_addr: dict[str, int] = {}
        region = Region("the main program's data", "main", *self.main_data)
        files = sorted((self.root / "asm" / "data").glob("*.s"))
        if not files:
            raise InputError(f"{self.rel(self.root / 'asm' / 'data')}: no data files (build.py's first run extracts "
                             "them from your ROM; see the README)")
        for path in files:
            label = None
            rel = self.rel(path)
            for k, line in enumerate(self.read_text(path, errors="replace").splitlines(), 1):
                m = re.match(r"\s*(?:glabel|dlabel|jlabel|alabel)\s+([A-Za-z_.$][\w.$]*)", line)
                if m:
                    label = m.group(1)
                    self.asm_labels[label] = f"{rel}:{k}"
                    continue
                if re.match(r"\s*(?:enddlabel|endlabel)\b", line):
                    label = None
                    continue
                # "/* ROM VRAM WORD */ .word ..." in data, "/* VRAM */ .space ..." in BSS: the line's address
                m = re.match(r"\s*/\*\s*([0-9A-F]+)(?:\s+([0-9A-F]{8}))?", line)
                addr = int(m.group(2) or m.group(1), 16) if m else None
                if addr is not None and label and label not in self.label_addr:
                    self.label_addr[label] = addr
                    if region.base <= addr < region.end:
                        region.labels[addr] = label
                m = re.search(r"\.word\s+(.*?)\s*$", line)
                if not m:
                    continue
                items = m.group(1).split(",")
                if addr is None or not label or not region.base <= addr < region.end:
                    # a word the tool cannot place would be a word it silently does not follow
                    self.errors.append(f"{rel}:{k}: a .word line without its address in a comment, outside a label "
                                       f"or outside the main program's data ({region.base:#x} to {region.end:#x})")
                    continue
                for n, item in enumerate(items):
                    sym = re.match(r"\s*([A-Za-z_][\w]*)", item)
                    num = re.match(r"\s*0x([0-9A-Fa-f]{1,8})\s*$", item)
                    if sym or num:
                        region.words.append(Word(addr + 4 * n, f"{rel}:{k}", sym.group(1) if sym else None,
                                                 None if sym else int(num.group(1), 16)))
        region.cuts = sorted(region.labels)
        region.words.sort(key=lambda w: w.addr)
        region.addrs = [w.addr for w in region.words]
        self.regions.append(region)

    def _mark_overlay_table(self) -> None:
        """The overlay table in the main program's data: its words that are overlay addresses are not followed
        (OVERLAY_TABLE_LABELS), and the same kind of word in any other label stops the tool, because nobody has
        decided what it means there."""
        region = self.regions[0]
        found: dict[str, int] = defaultdict(int)
        for w in region.words:
            value = w.value
            if w.name is not None:
                value = self.func_vram.get(w.name, self.symbols.get(w.name))
            if value is None or value < self.ovl_lo:
                continue
            label = region.piece(w.addr)[2]
            starts = sorted(n for n in self.at_vram.get(value, ()) if self.overlay(self.func_seg[n]) is not None)
            if label in OVERLAY_TABLE_LABELS:
                w.load_address = True
                self.table_words.append(w)
                found[label] += 1
            elif starts:
                self.errors.append(
                    f"{w.where}: the word {w.name or f'0x{value:08X}'} in the main program's data {label} is "
                    f"{value:#x}, where {' and '.join(starts)} start{'s' * (len(starts) == 1)}. Overlay addresses in "
                    f"the main program's data are followed only by choice: OVERLAY_TABLE_LABELS at the top of "
                    f"tools/port_filelist.py does not name {label}. Decide what the word is: an overlay's load "
                    "address (then add the label there), or a function that the main program calls (then teach the "
                    "tool to follow it)")
        bad = [f"OVERLAY_TABLE_LABELS: {x!r} is not a label of the main program's data in asm/data that holds an "
               "address in the overlays' range" for x in sorted(OVERLAY_TABLE_LABELS) if not found.get(x)]
        if bad:
            raise InputError("the port's choices at the top of tools/port_filelist.py name things the decompilation "
                             "does not have:\n    " + "\n    ".join(bad))

    def _read_overlay_data(self) -> None:
        """The data of each overlay the set's program has: one block of bytes each (a raw segment of build.json with
        the overlay's number, assets/ovl4_data.bin for overlay 4). Its labels are the build.json symbols inside it.
        Data names carry no overlay's mark, and other overlays have code, data or BSS at the same addresses, so three
        kinds of symbol are another overlay's and not a label of this data: one that C files use, none of which can
        see this overlay; one that no such file uses, at an address where a function of an overlay that this one
        cannot see starts; and a name func_... where such a function starts, whoever uses it (func_80144FE0, another
        name of overlay 3's func_80144FE0_ovl3, lies inside a table of overlay 4's data; a file of this program that
        uses it is an error at its line). A file uses a name here when the PC's code uses it or when the name stands
        in the file's text (comments left out), as tools/port_calls.py sorts them: a name that only N64 code uses
        (D_80147120, overlay 4's) is still that overlay's name. The symbols of NOT_LABELS are no labels either. Every
        32-bit word that may be an address is kept; what it is, is settled when a file reaches it (reach())."""
        for ov in self.overlays:
            area = f"overlay {ov}"
            mine = {"main", area} | {f"overlay {m}" for m in self.sees(area)}
            for s in self.ovl_data[ov]:
                path = self.root / s["incbin"]
                if not path.exists():
                    raise InputError(f"{s['incbin']}: missing (build.py's first run extracts it from your ROM)")
                blob = self.read_bytes(path)
                if len(blob) != s["end"] - s["start"]:
                    raise InputError(f"{s['incbin']}: {len(blob)} bytes, but build.json gives the segment "
                                     f"{s['name']} {s['end'] - s['start']}")
                region = Region(f"{area}'s data", area, s["vram"], s["vram"] + len(blob))
                for name, a in self.symbols.items():
                    if region.base <= a < region.end and name not in self.func_src and name not in NOT_LABELS:
                        users = self.users.get(name, set()) | self.text_users.get(name, set())
                        if not users & mine and (users or self._starts_unseen(a, area)):
                            continue        # another overlay's name for what it has at this address
                        if name.startswith("func_") and self._starts_unseen(a, area):
                            continue        # another overlay's function, also when a file of this program uses it
                        if a in region.labels:
                            name = min(name, region.labels[a])
                        region.labels[a] = name
                region.cuts = sorted(region.labels)
                for off in range(0, len(blob) - 3, 4):
                    w = struct.unpack_from(">I", blob, off)[0]
                    if 0x80000000 <= w < 0x80800000:      # the N64's memory, 8 MiB with the Expansion Pak
                        region.words.append(Word(region.base + off, f"{s['incbin']} +0x{off:X}", None, w))
                region.addrs = [w.addr for w in region.words]
                self.regions.append(region)
        # A run of function addresses that goes on past a label: one table would be read as two, and a file that uses
        # only the first label would lose the functions after the second.
        for region in self.regions:
            prev: tuple[int, str | None] | None = None      # (address, label) of the word before, if a function's
            for w in region.words:
                if not self.word_functions(w, region.area):
                    prev = None
                    continue
                label = region.piece(w.addr)[2]
                if prev is not None and prev[0] == w.addr - 4 and prev[1] != label:
                    self.errors.append(f"{w.where}: a run of function addresses goes on from {prev[1]} into {label}; "
                                       "one table would be read as two (check the symbols in build.json)")
                prev = (w.addr, label)

    # -- the C files --------------------------------------------------------------------------------------------------

    def read_c(self, read_port_decls: bool = True) -> None:
        """Reads every C file of build.json (those of overlays outside the set too: their names must be known to be
        refused), then the names the port's headers declare, then the data."""
        # A byte that is not UTF-8 does not stop the C reader.
        pp = Preprocessor(self.root / "include", PC_DEFINES, lambda path: self.read_text(path, errors="replace"))
        self.units: dict[str, Unit] = {}
        self.header_funcs: dict[str, Func] = {}
        # a header read from the same macros (its cache key) -> (the typedefs, the enumerators) it declares
        seen_headers: dict[tuple, tuple[set[str], set[str]]] = {}
        for src in sorted(set(self.func_src.values())):
            if not (self.root / src).exists():
                raise InputError(f"{src}: not found (build.json names it)")
            toks, includes = pp.run(self.root / src, src)
            P = Parser(toks, set(), set())
            unit = Unit(src)
            pos = 0
            for rel, a, b, key in includes + [(None, len(toks), len(toks), None)]:
                if pos < a:
                    part = P.unit(src, pos, a)
                    unit.funcs.update(part.funcs)
                    unit.vars.update(part.vars)
                    unit.file_refs += part.file_refs
                    unit.externs |= part.externs
                    unit.extern_objects |= part.extern_objects
                if rel is None:
                    break
                if key is not None and key in seen_headers:   # the same header tokens as before: their declarations too
                    P.typedefs |= seen_headers[key][0]
                    P.enums |= seen_headers[key][1]
                else:
                    before = (set(P.typedefs), set(P.enums))
                    hu = P.unit(rel, a, b)
                    for f in hu.funcs.values():
                        self.header_funcs.setdefault(f.name, f)
                    if key is not None:
                        seen_headers[key] = (P.typedefs - before[0], P.enums - before[1])
                pos = b
            self.units[src] = unit
        # What the port's two headers declare: include/port.h the functions the port supplies (port_fatal,
        # port_rom_read ...), include/port_decls.h the PC declarations of game functions and variables, among them
        # names that only the PC has. common.h includes both, port_decls.h as the last line of its TARGET_PC section,
        # but the reading above keeps only what a header defines, so each is read here on its own, with common.h's
        # typedefs. read_port_decls=False leaves port_decls.h out, for a control of --self-test.
        common = seen_headers.get(("include/common.h", ()), (set(), set()))
        self.port_decls: set[str] = set()
        for header in PORT_HEADERS if read_port_decls else PORT_HEADERS[:1]:
            toks, _ = pp.run(self.root / header, header)
            pu = Parser(toks, set(common[0]), set(common[1])).unit(header)
            self.port_decls |= pu.externs | set(pu.funcs)
        self._index_definitions()
        self._mark_overlay_table()
        self._read_overlay_data()

    def uses(self, src: str) -> list[tuple[str, int]]:
        """Every (name, line) that the file uses and does not declare itself. A file is compiled whole, so the uses of
        all its functions count, and those of its initialisers."""
        u = self.units[src]
        return [r for f in u.funcs.values() for r in f.refs] + u.file_refs

    def _index_definitions(self) -> None:
        self.global_funcs: dict[str, list[str]] = defaultdict(list)
        self.global_vars: dict[str, list[str]] = defaultdict(list)
        self.users: dict[str, set[str]] = defaultdict(set)       # name -> the areas whose files use it
        self.used_at: dict[str, list[tuple[str, int]]] = defaultdict(list)   # name -> (file, line) of each use
        self._by_overlay: dict[str, dict[int, list[str]]] = {}                # uses_by_overlay(), once computed
        for src, u in self.units.items():
            for f in u.funcs.values():
                if not f.static:
                    self.global_funcs[f.name].append(src)
            for v, (_, static) in u.vars.items():
                if not static:
                    self.global_vars[v].append(src)
            area = self.area(src)
            for name, line in self.uses(src):
                if name not in u.funcs and name not in u.vars:
                    self.users[name].add(area)
                    self.used_at[name].append((src, line))
        # The names that stand in each file's text, comments left out, whether the PC's code or the N64's uses them
        # (_read_overlay_data(), and tools/port_calls.py's own reading). The files were read before.
        self.text_users: dict[str, set[str]] = defaultdict(set)      # name -> the areas whose files hold it
        held: dict[str, list[str]] = defaultdict(list)                # a name of NOT_LABELS -> the files that hold it
        for src in sorted(self.units):
            text = re.sub(r"/\*.*?\*/|//[^\n]*", " ", self.read_text(self.root / src, errors="replace"), flags=re.S)
            for name in set(re.findall(r"[A-Za-z_]\w*", text)):
                self.text_users[name].add(self.area(src))
                if name in NOT_LABELS:
                    held[name].append(src)
        self.errors += [f"NOT_LABELS: {name} (0x{self.symbols.get(name, 0):08X}) stands in the text of "
                        f"{', '.join(held[name])}, so it may be a label after all" for name in sorted(held)]
        self.errors += [f"NOT_LABELS: {name} is not a build.json symbol" for name in sorted(NOT_LABELS)
                        if name not in self.symbols]
        self.errors += [f"OVERLAY_ENTRY_CALLS: {src} does not use {name} in the PC's code"
                        for src, name in sorted(OVERLAY_ENTRY_CALLS)
                        if src in self.units and all(n != name for n, _ in self.uses(src))]
        # port.h renames some functions under TARGET_PC (#define bcopy port_bcopy): new name -> old
        self.renamed = {}
        hdr = self.root / "include" / "port.h"
        for m in re.finditer(r"^#define\s+(\w+)\s+((?:port|n64)_\w+)\s*$", self.read_text(hdr), re.M):
            self.renamed[m.group(2)] = m.group(1)   # port_bcopy -> bcopy
        back = {v: k for k, v in self.renamed.items()}
        # every function of build.json must be defined in its file under TARGET_PC (perhaps under port.h's new name)
        for name, src in self.func_src.items():
            u = self.units[src]
            if name not in u.funcs and back.get(name) not in u.funcs and self.file_class(src) in ("game", "keep-SDK"):
                self.errors.append(f"{src}: does not define {name} under TARGET_PC (build.json says it does)")

    # -- names --------------------------------------------------------------------------------------------------------

    def functions_at(self, addr: int, area: str) -> list[str]:
        """The functions that start at addr, as code in `area` sees memory: the main program's; else its own
        overlay's; else that of each other overlay it can see (for the main program: each overlay the set's program
        has)."""
        names = self.at_vram.get(addr)
        if not names:
            return []
        by_overlay = defaultdict(list)
        for n in names:
            by_overlay[self.overlay(self.func_seg[n])].append(n)
        if None in by_overlay:
            return by_overlay[None][:1]
        sees = self.sees(area)
        if not self.is_main(area) and sees[0] in by_overlay:
            return by_overlay[sees[0]][:1]
        return [by_overlay[ov][0] for ov in sees if ov in by_overlay]

    def word_functions(self, w: Word, area: str) -> list[str]:
        """The functions whose address a word of data holds, as `area` sees memory; none for a word of the overlay
        table."""
        if w.load_address:
            return []
        if w.name is not None:
            t = self.resolve_global(w.name, area)
            return [n for _, n in ((t.file, t.name),) + t.others] if t and t.kind in ("func", "alias") else []
        return self.functions_at(w.value, area)

    def _starts_unseen(self, addr: int, area: str) -> bool:
        """Whether a function of an overlay that `area` cannot see starts at addr."""
        sees = self.sees(area)
        return any(self.overlay(self.func_seg[n]) not in sees + (None,) for n in self.at_vram.get(addr, ()))

    def can_see(self, files: list[str], area: str) -> list[str]:
        """Those of `files` that a file of `area` can use: files of the main program, and files of an overlay that
        `area` can see."""
        sees = {f"overlay {ov}" for ov in self.sees(area)} | {"main"}
        return [f for f in files if self.area(f) in sees]

    def at_address(self, addr: int, overlays) -> str:
        """In words, what each of `overlays` has at an address."""
        parts = []
        for ov in sorted(overlays):
            lo, hi = self.ovl_code[ov]
            starts = [n for n in self.at_vram.get(addr, ()) if self.overlay(self.func_seg[n]) == ov]
            if starts:
                parts.append(f"the start of overlay {ov}'s function {starts[0]}")
            elif lo <= addr < hi:
                at = self.ovl_starts[ov][bisect.bisect_right(self.ovl_starts[ov], addr) - 1]
                inside = next(n for n in self.at_vram[at] if self.overlay(self.func_seg[n]) == ov)
                parts.append(f"inside overlay {ov}'s code (in {inside})")
            elif any(s["vram"] <= addr < s["vram"] + s["end"] - s["start"] for s in self.ovl_data[ov]):
                parts.append(f"in overlay {ov}'s data")
            elif addr >= self.ovl_span[ov][1]:
                parts.append(f"after overlay {ov}'s data (its BSS, or memory the game uses for something else)")
        return "; ".join(parts)

    def _outside(self, name: str, files: list[str], area: str) -> Target:
        """A function or variable that C files define, none of which a file of `area` can use."""
        where = self.area(files[0])
        ov = int(where.split()[1])
        why = "which this program does not have" if ov not in self.overlays else \
            f"which is never in memory together with {self.area_words(area)}"
        return Target("outside", files[0], name, note=f"is in {where} ({files[0]}), {why}")

    def resolve(self, name: str, src: str, redirect: dict[str, str]) -> Target | None:
        """What `name`, used in the file `src`, stands for; None when it is nothing the tool knows."""
        u = self.units[src]
        if name in u.funcs or name in u.vars:
            return Target("local", src, name)
        return self.resolve_global(redirect.get(name, name), self.view(src))

    def resolve_global(self, name: str, area: str) -> Target | None:
        """What a name that is not the using file's own stands for, as a file of `area` sees memory."""
        cands = self.global_funcs.get(name) or self.global_funcs.get(self.renamed.get(name, ""), [])
        if not cands and name in self.func_src:
            # a function of build.json that its file does not define in C under TARGET_PC: only possible for code the
            # port replaces
            cands = [self.func_src[name]]
        if cands:
            mine = self.can_see(cands, area)
            if not mine and re.fullmatch(r"func_[0-9A-F]{8}", name) and self.func_vram.get(name) == int(name[5:], 16):
                # Overlay 4's functions are named by their address alone, so the name stands for whatever function
                # starts there in the overlays this file can see (func_800D9960 is overlay 1's func_800D9960_ovl1 in
                # a program with overlay 1 and without overlay 4). A name with an overlay's mark (_ovl1) names that
                # overlay's function alone.
                fns = self.functions_at(self.func_vram[name], area)
                if fns:
                    return Target("alias", self.func_src[fns[0]], fns[0], tuple((self.func_src[n], n) for n in fns[1:]))
            if not mine:
                return self._outside(name, cands, area)
            if len(mine) > 1:
                self.errors.append(f"{name} is defined in more than one file: {mine}")
            t = Target("func", mine[0], name)
            if self.area(mine[0]) != area and name in self.func_vram:
                # An overlay's function used from outside that overlay, by its address name: the name stands for
                # whatever is loaded at the address, so in a set with more overlays, for each one's function there.
                t.others = tuple((self.func_src[n], n) for n in self.functions_at(self.func_vram[name], area)
                                 if n != name)
            return t
        if name in self.global_vars:
            mine = self.can_see(self.global_vars[name], area)
            if not mine:
                return self._outside(name, self.global_vars[name], area)
            return Target("cdata", mine[0], name)
        if name in self.symbols:
            addr = self.symbols[name]
            fns = self.functions_at(addr, area)
            if fns:
                return Target("alias", self.func_src[fns[0]], fns[0], tuple((self.func_src[n], n) for n in fns[1:]))
            if addr < 0x80000000:
                return Target("rom", None, name)
            if any(lo <= addr < hi for seg, (lo, hi) in self.text.items() if self.overlay(seg) is None):
                return Target("main-code-area", None, name)
            if addr >= self.ovl_lo:
                return self._in_overlay_range(name, addr, area)
            return Target("data", None, name)
        if name in self.asm_labels:
            return Target("data", None, name)
        if re.fullmatch(r"D_[0-9A-F]{8}", name) and self.main_data[0] <= int(name[2:], 16) < self.main_data[1]:
            # A place in the main program's data that has no label of its own, named by its address: PC code may name
            # a place inside a labelled block that way, where the N64 code reaches it from another label. (Not so in
            # an overlay's data: there a name must be a build.json symbol, or a removed symbol would go unnoticed.)
            return Target("data", None, name)
        if name in self.header_funcs:
            return Target("inline", None, name)
        if name in self.port_decls:
            return Target("port", None, name)
        return None

    def _in_overlay_range(self, name: str, addr: int, area: str) -> Target:
        """A build.json symbol in the overlays' address range that is not where a function the file can see starts.
        Data names carry no overlay's mark, so the address decides.
        - It is data when an overlay the file can see has its data there, or memory after its data (its BSS, and the
          memory the game allocates). Not so for a name func_...: build.json gives that name only where a function
          starts, so where a function of an overlay the file cannot see starts (func_80144FE0, overlay 3's function,
          lies in a table of overlay 4's data), the name is that function's, and an error.
        - Inside the code of the using file's own overlay it is that overlay's own name ("own-code"): the file runs
          only while its overlay is loaded, so the name cannot mean another overlay's memory. The C reaches a table of
          the overlay's data from an address below the table (D_80143CE6[i], where i never is below a certain number).
          It is not an error, and --surface lists these names. But it is an error when a function of an overlay the
          file cannot see starts exactly there (the name is that function's), and when files of another overlay use
          the name too (it is that overlay's name for its data or BSS: D_800F2954, overlay 1's data).
        - For a file of the main program, inside the code of every overlay it can see, the name cannot be theirs: it
          belongs to an overlay with something else at that address. An error."""
        sees = self.sees(area)
        unseen = sorted(set(self.ovl_code) - set(sees))
        others = self.at_address(addr, unseen)
        there = f". At that address: {others}" if others else ""
        if any(addr >= self.ovl_code[ov][1] for ov in sees):
            starts = [n for n in self.at_vram.get(addr, ()) if self.overlay(self.func_seg[n]) in unseen]
            if name.startswith("func_") and starts:
                return Target("outside", self.func_src[starts[0]], name,
                              note=f"is 0x{addr:08X}, the start of {' and '.join(starts)}, a function of an overlay "
                                   f"that this file cannot see. For this file that address is "
                                   f"{self.at_address(addr, sees) or 'no overlay'}, but a name func_... stands for "
                                   "the function that starts there")
            return Target("data", None, name)
        inside = [ov for ov in sees if self.ovl_code[ov][0] <= addr < self.ovl_code[ov][1]]
        foreign = sorted(self.users.get(name, set()) - {"main", area})
        if inside and not self.is_main(area) and inside[0] == sees[0] and not self._starts_unseen(addr, area) \
                and not foreign:
            return Target("own-code", None, name)
        if inside and foreign and not self._starts_unseen(addr, area):
            return Target("code-middle", None, name,
                          note=f"is 0x{addr:08X}, {self.at_address(addr, inside)}, where no function starts. Files of "
                               f"{', '.join(foreign)} use the name too, so it is their name for what they have there, "
                               f"which this file cannot see{there}")
        if inside:
            return Target("code-middle", None, name,
                          note=f"is 0x{addr:08X}, {self.at_address(addr, inside)}, where no function starts. The "
                               f"name belongs to an overlay that this file cannot see{there}")
        return Target("code-middle", None, name,
                      note=f"is 0x{addr:08X}, in the overlays' address range, where this program has no overlay"
                           + there)

    def dispatched_entry(self, src: str, name: str, at: int | None) -> bool:
        """Whether `name`, used in `src`, is the PC's choice of one overlay's entry for a call of OVERLAY_ENTRY_CALLS.
        The N64 code of such a file calls an address where several overlays have a function, and reaches the one that
        is loaded. Its PC code asks port_loaded_overlay and calls that overlay's function by its marked name
        (func_80106760_ovl3 beside the entry call's func_80106760_ovl2; see OVERLAY_ENTRY_CALLS). Such a name
        stands for its own overlay's function alone when it has an overlay's mark, starts at the entry call's address,
        and its overlay is one that the entry call reaches. Any other marked name keeps the ambiguity check."""
        mark = re.search(r"_ovl(\d)$", name)
        if mark is None or at is None or name not in self.func_seg:
            return False
        overlay = self.overlay(self.func_seg[name])
        for (entry_src, entry_name), overlays in self.entry_calls.items():
            entry_at = self.func_vram.get(entry_name, self.symbols.get(entry_name))
            if entry_src == src and entry_at == at and overlay in overlays:
                return True
        return False

    def ambiguity(self, name: str, t: Target, view: str) -> str | None:
        """Why a name that a file reads with `view` stands for more than one overlay's code or memory, which the
        tool must not choose between on its own; None when it stands for one at most. A function's name or address is
        that when functions of several overlays of the view start there (the file of the main program that calls
        func_800EE640, where overlays 1 and 4 both have one, and MAIN_VIEWS does not name it); a data name in the
        overlays' range when its address lies in the memory of several overlays of the view, none of them the file's
        own (the main program's D_801594D8 lies in the BSS of overlays 2, 3, 4 and 5)."""
        if t.kind in ("func", "alias"):
            fns = [n for _, n in ((t.file, t.name),) + t.others if n in self.func_seg]
            ovs = sorted({self.overlay(self.func_seg[n]) for n in fns} - {None})
            if len(ovs) < 2:
                return None
            addr = self.func_vram[fns[0]]
            what = f"0x{addr:08X}, where {' and '.join(fns)} start"
        elif t.kind == "data":
            addr = self.address_of(name)
            if addr is None or addr < self.ovl_lo:
                return None
            ovs = self.meanings(name, addr, view)
            if len(ovs) < 2:
                return None
            what = f"0x{addr:08X}: {self.at_address(addr, ovs)}"
        else:
            return None
        fix = "name the file in MAIN_VIEWS at the top of tools/port_filelist.py, with the overlay it runs beside" \
            if self.is_main(view) else "give the name the mark of the overlay it means (_ovl2), or name the call in " \
                                       "OVERLAY_ENTRY_CALLS if it calls the loaded overlay's entry"
        return (f"is {what}. Overlays {' and '.join(map(str, ovs))} are in the view of "
                f"{self.area_words(view)}, and which one the name means depends on which is loaded: the tool does not "
                f"choose. Decide which: {fix}")

    def uses_by_overlay(self, name: str) -> dict[int, list[str]]:
        """The uses of a name in files of overlays: overlay -> ["file:line", ...]."""
        if name not in self._by_overlay:
            out: dict[int, list[str]] = defaultdict(list)
            for src, line in self.used_at.get(name, ()):
                ov = self.overlay(self.file_seg[src])
                if ov is not None:
                    out[ov].append(f"{src}:{line}")
            self._by_overlay[name] = out
        return self._by_overlay[name]

    def collision(self, name: str, src: str) -> tuple[str | None, set[tuple[int, int]]]:
        """Whether a name that a file of an overlay uses is also used by files of another overlay of the set that is
        never in memory together with it, at an address in the memory of one of the two: then each overlay means its
        own variable or code by the same name (a collision; PortPlanNoMercy.md section 2), and the PC, where a name is
        one variable, cannot give each its own. Returns (the note of the error, the pairs of overlays), or (None,
        set()). Names of C functions and variables are not data names, and an address that lies in neither overlay's
        memory (overlay 1's, used by files of overlays 2 and 3; memory above every overlay) is the same memory for
        both."""
        area = self.area(src)
        if self.is_main(area) or name in self.global_funcs or name in self.global_vars:
            return None, set()
        addr = self.address_of(name)
        if addr is None or addr < self.ovl_lo:
            return None, set()
        own, mem = int(area.split()[1]), self.in_memory(addr)
        others: dict[int, list[str]] = defaultdict(list)
        for ov, at in self.uses_by_overlay(name).items():
            if ov != own and ov in self.overlays and not self.together(own, ov) and (own in mem or ov in mem):
                others[ov] = at
        if not others:
            return None, set()
        uses = "; ".join(f"overlay {ov} at {', '.join(sorted(set(at))[:3])}"
                         f"{f' and {len(set(at)) - 3} more' if len(set(at)) > 3 else ''}"
                         for ov, at in sorted(others.items()))
        return (f"is used by {area} here and by files of overlays that are never in memory together with it ({uses}). "
                f"At 0x{addr:08X}: {self.at_address(addr, [own] + sorted(others)) or 'memory beyond their data'}. "
                "Each overlay means its own memory by the name, and on the PC a name is one variable: a collision. "
                "Give "
                f"one overlay's files a name of their own ({name}_ovl{own})",
                {tuple(sorted((own, ov))) for ov in others})

    def address_of(self, name: str) -> int | None:
        """The address of a data name: a build.json symbol, an asm/data label, or a D_ name that spells it out."""
        if name in self.symbols:
            return self.symbols[name]
        if name in self.label_addr:
            return self.label_addr[name]
        return int(name[2:], 16) if re.fullmatch(r"D_[0-9A-F]{8}", name) else None

    def region_at(self, addr: int, area: str) -> Region | None:
        """The block of ROM-filled data that holds addr, as a file of `area` sees memory."""
        sees = {f"overlay {ov}" for ov in self.sees(area)} | {"main"}
        for region in self.regions:
            if region.base <= addr < region.end and region.area in sees:
                return region
        return None

    def reach(self, addr: int, area: str) -> Reach:
        """The functions whose addresses the data at addr holds, as a file of `area` sees memory, also through other
        data that it points at. The data at an address is the piece from that address up to the next label. A word
        that is an address inside another piece leads to that piece from that address on."""
        key = (addr, area)
        if key in self._reach:
            return self._reach[key]
        out = Reach()
        todo = deque([(addr, area)])
        done: dict[tuple[int, int], int] = {}      # (region, piece start) -> the lowest address read from
        while todo:
            a, view = todo.popleft()
            region = self.region_at(a, view)
            if region is None:
                continue
            start, end, _ = region.piece(a)
            piece = (id(region), start)
            if piece in done and done[piece] <= a:
                continue
            done[piece] = a
            for w in region.words_in(a, end):
                if w.load_address:
                    continue
                if w.name is not None:
                    t = self.resolve_global(w.name, region.area)
                    if t is None:
                        out.unresolved.append((w.name, w.where))
                    elif t.kind in ("outside", "code-middle"):
                        out.outside.append((w.name, w.where, t.note))
                    elif t.kind in ("func", "alias"):
                        out.funcs += [(n, f, w.where, w.addr) for f, n in ((t.file, t.name),) + t.others]
                    elif t.kind == "data" and self.address_of(w.name) is not None:
                        todo.append((self.address_of(w.name), region.area))
                    continue
                fns = self.functions_at(w.value, region.area)
                ovs = sorted({self.overlay(self.func_seg[n]) for n in fns} - {None})
                if len(ovs) > 1:
                    # data of overlay 1 that holds an address where overlays 2, 3 and 5 each have a function: which
                    # one it means depends on which is loaded (none does so in the decompilation as it is)
                    out.outside.append((f"0x{w.value:08X}", w.where,
                                        f"is where {' and '.join(fns)} start, functions of overlays "
                                        f"{' and '.join(map(str, ovs))}, which may each be loaded beside "
                                        f"{region.area}: the tool does not choose"))
                elif fns:
                    out.funcs += [(n, self.func_src[n], w.where, w.addr) for n in fns]
                elif self.region_at(w.value, region.area) is not None:
                    todo.append((w.value, region.area))
        self._reach[key] = out
        return out


# =====================================================================================================================
# The walk
# =====================================================================================================================

@dataclass
class Result:
    files: list[str]                                   # the list, sorted
    leaves: dict[str, set[str]]                        # replaced file -> the names the listed files use in it
    why: dict[str, tuple[str, int, str]]               # file -> (the file that reached it, line, the name it used)
    unresolved: list[tuple[str, int, str]]
    outside: list[tuple[str, int, str, str]]           # (file, line, name, why): a name of an overlay it cannot see
    other: dict[str, set[str]]                         # data, port, rom ... -> names
    tables: dict[str, set[str]] = field(default_factory=dict)   # data name -> the functions the walk took from it
    # the main program's uses of an overlay's function by name: (file, line, the name, the function, its file, whether
    # the file declares the name as a variable)
    crossings: set[tuple[str, int, str, str, str, bool]] = field(default_factory=set)
    overlay_data: dict[str, set[str]] = field(default_factory=dict)   # overlay-range data name -> main files using it
    followed: set[int] = field(default_factory=set)    # the addresses of the data words the walk took a function from
    added: list[str] = field(default_factory=list)     # files no root reaches, listed by SET_WHOLE_OVERLAYS
    # calls of the loaded overlay's entry (OVERLAY_ENTRY_CALLS): (file, line, the name, the entries it reaches)
    entry_calls: set[tuple[str, int, str, tuple[str, ...]]] = field(default_factory=set)
    # names that two overlays never in memory together both use for their own memory: name -> the pairs of overlays
    collisions: dict[str, set[tuple[int, int]]] = field(default_factory=dict)
    collision_uses: dict[str, set[tuple[str, int]]] = field(default_factory=dict)   # name -> (file, line) of each
    # names that more than one overlay of the using file's view gives a meaning: name -> the files that use them
    ambiguous: dict[str, set[str]] = field(default_factory=dict)
    # functions of STAND_INS that listed files use: name -> the files that use them
    stand_ins: dict[str, set[str]] = field(default_factory=dict)


def walk(d: Decomp, roots: list[str], redirect: dict[str, str], whole: tuple[int, ...] = ()) -> Result:
    """From the roots, follows names file by file. A file is compiled whole, so every name any of its functions uses
    counts. Replaced files (SDK, REPLACED_GAME_FILES) end the walk; a name of an overlay the file cannot see is an
    error. When the walk is done, every compiled file of the overlays in `whole` that it did not reach is added as a
    root of its own (Result.added) and the walk goes on from those."""
    why: dict[str, tuple[str, int, str]] = {}
    queue: deque[str] = deque()
    res = Result([], defaultdict(set), why, [], [], defaultdict(set), defaultdict(set), set(), defaultdict(set),
                 collisions=defaultdict(set), collision_uses=defaultdict(set), ambiguous=defaultdict(set),
                 stand_ins=defaultdict(set))
    for r in roots:
        src = d.func_src.get(r)
        if src is None or r not in d.units[src].funcs or d.file_class(src) not in ("game", "keep-SDK"):
            raise InputError(f"root {r}: not a function defined in C that the set's program compiles (game code or "
                             "kept SDK code of the main program or of an overlay the set has)")
        if src not in why:
            why[src] = ("root", 0, r)
            queue.append(src)
    seen = set(queue)
    pending = bool(whole)
    while queue or pending:
        if not queue:                                 # the roots' walk is done: the rest of the whole overlays
            pending = False
            for src in sorted(d.units):
                ov = d.overlay(d.file_seg[src])
                if ov in whole and src not in seen and d.file_class(src) in ("game", "keep-SDK"):
                    seen.add(src)
                    why[src] = ("root", 0, f"{src}: every file of overlay {ov} is listed (SET_WHOLE_OVERLAYS)")
                    res.added.append(src)
                    queue.append(src)
            continue
        src = queue.popleft()
        if d.file_class(src) not in ("game", "keep-SDK"):
            continue
        res.files.append(src)
        area = d.area(src)
        view = d.view(src)
        for name, line in d.uses(src):
            t = d.resolve(name, src, redirect)
            # an experiment's --redirect: the errors name both the name in the file and the name it is read as
            shown = f"{name} (read as {redirect[name]} by --redirect)" if name in redirect else name
            if t is None:
                res.unresolved.append((src, line, shown))
                continue
            if t.kind == "outside" and t.name in d.stand_ins:
                res.stand_ins[t.name].add(src)   # the port's stand-in (STAND_INS): not followed
                continue
            if t.kind in ("outside", "code-middle"):
                res.outside.append((src, line, shown, t.note))
                continue
            at = d.func_vram.get(name, d.symbols.get(name))
            entries = [d.slot_function(ov, at) for ov in d.entry_calls.get((src, name), ()) if ov in d.overlays]
            if entries and t.kind in ("func", "alias"):
                # a call of the loaded overlay's entry: each such overlay's entry, whatever the name's own overlay
                t = Target(t.kind, d.func_src[entries[0]], entries[0], tuple((d.func_src[n], n) for n in entries[1:]))
                res.entry_calls.add((src, line, name, tuple(entries)))
            elif t.kind == "func" and d.dispatched_entry(src, name, at):
                # the PC's choice among the loaded overlays' entries (docs/port.md, "Whole overlays"): the name, with
                # its overlay's mark, stands for that overlay's function alone
                t = Target("func", t.file, t.name)
            elif t.kind != "local":
                note = d.ambiguity(name, t, view)
                if note is not None:
                    res.outside.append((src, line, shown, note))
                    res.ambiguous[name].add(src)
                    continue
            if t.kind != "local":
                note, pairs = d.collision(name, src)
                if note is not None:
                    res.outside.append((src, line, shown, note))
                    res.collisions[name] |= pairs
                    res.collision_uses[name].add((src, line))
            targets = []
            if t.file and t.kind != "local":
                for file, fn in ((t.file, t.name),) + t.others:
                    targets.append((file, fn, name if name == fn else f"{name} = {fn}"))
                    if area == "main" and d.area(file) != "main" and t.kind in ("func", "alias"):
                        res.crossings.add((src, line, name, fn, file, name in d.units[src].extern_objects))
            if t.kind == "data":
                res.other["data"].add(name)
                addr = d.address_of(redirect.get(name, name))
                if addr is not None and addr >= d.ovl_lo and area == "main":
                    res.overlay_data[name].add(src)
                r = d.reach(addr, view) if addr is not None else Reach()
                for pname, where in r.unresolved:
                    res.unresolved.append((src, line, f"{pname} (an address in the data {name}, {where})"))
                for pname, where, note in r.outside:
                    res.outside.append((src, line, f"{pname} (an address in the data {name}, {where})", note))
                for fn, file, where, word in r.funcs:
                    targets.append((file, fn, f"{name} (data holding the address of {fn})"))
                    res.tables[name].add(fn)
                    res.followed.add(word)
            elif t.kind not in ("func", "alias", "local"):
                res.other[t.kind].add(name)
            for g, gname, how in targets:
                if d.file_class(g) in ("drop-SDK", "drop-game"):
                    orig = d.renamed.get(gname)
                    res.leaves[g].add(f"{orig} (PC: {gname})" if orig else gname)
                if g not in seen:
                    seen.add(g)
                    why[g] = (src, line, how)
                    queue.append(g)
    res.files.sort()
    return res


def find_files(root: Path, roots: list[str], redirect: dict[str, str], read_port_decls: bool = True,
               overlays: tuple[int, ...] = (), whole: tuple[int, ...] = (),
               views: dict[str, tuple[int, ...] | None] | None = None,
               drop_calls: list[tuple[str, str]] | None = None,
               stand_ins: tuple[str, ...] = ()) -> tuple[Decomp, Result]:
    """Reads the decompilation at `root` and walks from the roots. Raises InputError when the inputs stop it.
    For the controls of --self-test: `views` changes MAIN_VIEWS (file -> overlays, or None to take the file out), and
    `drop_calls` takes (file, name) pairs out of OVERLAY_ENTRY_CALLS. `stand_ins`: the set's STAND_INS."""
    d = Decomp(root, overlays)
    d.stand_ins = set(stand_ins)
    for src, ovs in (views or {}).items():
        if ovs is None:
            d.main_views.pop(src, None)
        else:
            d.main_views[src] = ovs
    for key in drop_calls or ():
        d.entry_calls.pop(key, None)
    d.read_c(read_port_decls)
    for name in sorted(d.stand_ins):
        ov = d.overlay(d.func_seg[name]) if name in d.func_seg else None
        if ov is None or ov in d.overlays:
            raise InputError(f"STAND_INS: {name} is not a function of an overlay that the set's program does not have")
    return d, walk(d, roots, redirect, whole)


def reached_from_replaced(d: Decomp) -> set[int]:
    """The addresses of the data words holding a function's address that data used by replaced files reaches (the SDK
    code the port replaces, and REPLACED_GAME_FILES). The walk does not follow such a word for a reason: only code that
    the port replaces with its own uses it (the main program's tables of libmus, for example). Files of the game that
    the walk does not reach do not count: a table that a label cut off can hold the address of a function that uses
    the table, which then would explain its own loss."""
    if d.replaced_words is not None:
        return d.replaced_words
    errors = list(d.errors)
    words: set[int] = set()
    for src in sorted(d.units):
        if d.file_class(src) not in ("drop-SDK", "drop-game"):
            continue
        for name, _ in d.uses(src):
            t = d.resolve(name, src, {})
            addr = d.address_of(name) if t is not None and t.kind == "data" else None
            if addr is not None:
                words |= {word for *_, word in d.reach(addr, d.area(src)).funcs}
    d.errors[:] = errors        # a problem of a replaced file is not this list's
    d.replaced_words = words
    return words


def unreached_words(d: Decomp, res: Result) -> list[tuple[Region, str | None, list[Word]]]:
    """The words of data that hold a function's address and that the walk does not follow, and that no replaced file
    reaches either (reached_from_replaced()), by block of data and label. Nothing that the port has explains them, so
    the likeliest cause is a label that cuts a table of function addresses in two: a symbol added to build.json after
    an empty entry of the table (D_80144CF0 has five), which the check of runs of function addresses cannot see. The
    functions after it would be missing from the list. (Data that only unreached game code uses would stop the tool
    too: on the decompilation as it is, every such word is followed or reached from replaced code.)"""
    outside = reached_from_replaced(d)
    found: dict[tuple[int, str | None], list[Word]] = defaultdict(list)
    regions = {}
    for region in d.regions:
        for w in region.words:
            if w.addr not in res.followed and w.addr not in outside and d.word_functions(w, region.area):
                label = region.piece(w.addr)[2]
                found[(id(region), label)].append(w)
                regions[id(region)] = region
    return [(regions[r], label, words) for (r, label), words in found.items()]


def problems(d: Decomp, res: Result) -> tuple[int, list[str]]:
    """The error lines of a finished walk, in the order they are printed, and the exit status they give."""
    lines = [f"error: {msg}" for msg in dict.fromkeys(d.errors)]
    status = 2 if lines else 0
    for region, label, words in unreached_words(d, res):
        fns = sorted({n for w in words for n in d.word_functions(w, region.area)})
        where = label or "the part before its first label"
        hold = "holds" if len(words) == 1 else "hold"
        lines.append(f"error: {region.what}: {plural(len(words), 'word')} in {where} {hold} the address of a function "
                     f"({', '.join(fns[:4])}{' ...' * (len(fns) > 4)}; first at {words[0].where}), and nothing "
                     "reaches them: no listed file, and no replaced file. A label "
                     "most likely cuts a table of function addresses in two, so the list may be short: check the "
                     "symbols in build.json (or the labels in asm/data) just before them")
        status = status or 1
    listed, replaced = set(res.files), reached_from_replaced(d)
    for region in d.regions:
        for w in region.words:
            if w.addr in res.followed or w.addr not in replaced:
                continue
            fns = [n for n in d.word_functions(w, region.area)
                   if d.file_class(d.func_src[n]) in ("game", "keep-SDK") and d.func_src[n] not in listed]
            if fns:
                where = region.piece(w.addr)[2] or "the part before its first label"
                lines.append(f"error: {region.what}: the word at {w.where} in {where} holds the address of "
                             f"{', '.join(fns)}, which the port compiles and the list does not hold, and only data "
                             "that replaced files use reaches the word. The port's own code for those files would "
                             "have to call the function: add it as a root, or to the replaced files")
                status = status or 1
    for src, line, name in sorted(set(res.unresolved)):
        lines.append(f"{src}:{line}: error: '{name}' names nothing this tool knows: not a function or variable of the "
                     "decompilation (a C file, a build.json symbol, an asm/data label) and not declared by "
                     "include/port.h or include/port_decls.h")
        status = status or 1
    for src, line, name, note in sorted(set(res.outside)):
        lines.append(f"{src}:{line}: error: '{name}' {note}")
        status = status or 1
    return status, lines


def unfollowed(d: Decomp, res: Result) -> dict[str, list[tuple[Word, str | None, list[str]]]]:
    """The words of data that hold a function's address and that the walk did not follow, by block of data: each with
    the label it lies in and the functions. No listed file uses a name that leads to them."""
    return {region.what: [(w, region.piece(w.addr)[2], d.word_functions(w, region.area)) for w in region.words
                          if w.addr not in res.followed and d.word_functions(w, region.area)]
            for region in d.regions}


def function_words(d: Decomp) -> dict[str, int]:
    """How many words of each block of data hold a function's address, as the block's own code sees memory."""
    return {region.what: sum(bool(d.word_functions(w, region.area)) for w in region.words) for region in d.regions}


# =====================================================================================================================
# Output
# =====================================================================================================================

# How the output names the classes of files (Decomp.file_class), the kinds of names (Target.kind) and the areas.
_CLASS_WORDS = {"game": "game", "keep-SDK": "kept SDK", "drop-SDK": "Nintendo SDK code that the port replaces",
                "drop-game": "game code that the port replaces"}
_KIND_WORDS = {"main-code-area": "inside the main program's code", "cdata": "C variable", "rom": "ROM address",
               "inline": "inline helper of a header", "port": "port name",
               "own-code": "an overlay's name for an address inside its own code"}
_AREA_WORDS = {"main": "main program"}


def parts(d: Decomp, files: list[str]) -> str:
    """How many of `files` each part of the program has: "362 main program game, 19 main program kept SDK, ..."."""
    counts: dict[tuple[str, str], int] = defaultdict(int)
    for f in files:
        counts[(d.area(f), d.file_class(f))] += 1
    return ", ".join(f"{n} {_AREA_WORDS.get(area, area)} {_CLASS_WORDS.get(cls, cls)}"
                     for (area, cls), n in sorted(counts.items())) or "none"


def summary(d: Decomp, res: Result, set_name: str, roots: list[str], beyond: list[str] | None = None) -> list[str]:
    """The summary on standard error. `beyond`: the listed files that the set "match" does not list, for another
    set."""
    parts_text = parts(d, res.files)
    tables = ", ".join(f"{k} ({len(v)})" for k, v in sorted(res.tables.items())) or "none"
    total, left = function_words(d), unfollowed(d, res)
    words = "; ".join(f"{what} {total[what]}, {total[what] - len(left[what])} followed" for what in total)
    labels = sorted({label or "no label" for rows in left.values() for _, label, _ in rows})
    replaced = reached_from_replaced(d)
    lost = sorted({label or "no label" for rows in left.values() for w, label, _ in rows if w.addr not in replaced})
    crossing_files = {src for src, *_ in res.crossings}
    as_data = sum(1 for c in res.crossings if c[5])
    lines = [f"port_filelist: set {set_name}, {len(res.files)} files: {parts_text}",
             f"  roots: {', '.join(roots)}",
             f"  files that no root reaches, listed because their whole overlay is (SET_WHOLE_OVERLAYS): "
             f"{len(res.added)}",
             f"  function addresses taken from data: {tables}",
             f"  words of data that hold a function's address: {words}"
             + (f" (not followed: those of {', '.join(labels)}, which no listed file uses; --surface lists them)"
                if labels else ""),
             "  of them reached by nothing, not even by replaced code (an error): "
             + (", ".join(lost) if lost else "none"),
             f"  the overlay table (OVERLAY_TABLE_LABELS): {plural(len(d.table_words), 'word')} with an overlay "
             f"address in {plural(len({d.regions[0].piece(w.addr)[2] for w in d.table_words}), 'label')}, load "
             "addresses, not followed",
             f"  the main program's uses of overlay functions by name: {len(res.crossings)} in "
             f"{plural(len(crossing_files), 'file')}"
             + (f", {as_data} of them as a variable, not a function" if as_data else "") + " (--surface lists them)",
             f"  replaced files the set calls into: {len(res.leaves)} (--surface lists them)",
             f"  {d.game_ld_note}"]
    if d.stand_ins:
        unused = sorted(d.stand_ins - set(res.stand_ins))
        lines.append(f"  functions of overlays outside the set that the port stands in for (STAND_INS): "
                     f"{len(res.stand_ins)} used" + (f", not used: {', '.join(unused)}" if unused else "")
                     + " (--surface lists them)")
    if len(d.overlays) > 1:
        # only for a program with more than one overlay, so that the summary of the set "match" stays as it was
        entries = ", ".join(f"overlay {ov} {d.entry[ov]} (row {OVERLAY_TABLE_ROWS[ov]}, load address "
                            f"0x{d.ovl_row[ov][2]:08X}, memory to 0x{d.ovl_mem[ov][1]:08X})" for ov in d.overlays)
        pairs: dict[tuple[int, int], int] = defaultdict(int)
        for name, ps in res.collisions.items():
            for pair in ps:
                pairs[pair] += 1
        uses = sum(len(at) for at in res.collision_uses.values())
        calls = sorted({(src, name) for src, _, name, _ in res.entry_calls})
        lines[2:2] = [f"  the overlays' entries (the overlay table): {entries}"]
        lines += [f"  calls of the loaded overlay's entry points (OVERLAY_ENTRY_CALLS): "
                  + (", ".join(f"{name} in {src}" for src, name in calls) or "none"),
                  f"  files of the main program with a view of their own (MAIN_VIEWS): "
                  f"{sum(1 for f in res.files if f in d.main_views)}",
                  f"  names that two overlays never in memory together both use for their own memory (collisions, an "
                  f"error at each use): {len(res.collisions)} names, {uses} uses"
                  + (" (" + ", ".join(f"overlays {a} and {b}: {n}" for (a, b), n in sorted(pairs.items())) + ")"
                     if pairs else ""),
                  "  names that more than one overlay of the file's view gives a meaning (an error): "
                  + (", ".join(sorted(res.ambiguous)) or "none")]
    if beyond is not None:
        lines.append(f"  files beyond the set match: {len(beyond)}: {parts(d, beyond)}")
    return lines


def surface(d: Decomp, res: Result) -> str:
    """--surface: what the listed files use outside the list, and where the main program reaches into an overlay, one
    tab-separated row each (the docstring at the top of this file describes the rows)."""
    rows = []
    for g in sorted(res.leaves):
        stem = Path(g).stem
        why = REPLACED_GAME_FILES.get(stem) or d.sdk_lib.get(stem, "")
        rows.append(f"replaced\t{g}\t{_CLASS_WORDS[d.file_class(g)]} ({why})\t{', '.join(sorted(res.leaves[g]))}")
    for name in sorted(res.stand_ins):
        rows.append(f"stand-in\t{name}\t{d.func_src[name]}\t{', '.join(sorted(res.stand_ins[name]))}\tthe port "
                    "gives it a stand-in (STAND_INS)")
    for src, line, name, fn, file, as_data in sorted(res.crossings):
        how = "the file declares the name as a variable, not a function: it reads the function's address as data" \
            if as_data else "called, or its address taken"
        rows.append(f"crossing\t{src}:{line}\t{name}\t{fn} ({file})\t{how}")
    # the rows of a program with more than one overlay, so that --surface of the set "match" stays as it was
    several = len(d.overlays) > 1
    for src, line, name, entries in sorted(res.entry_calls) if several else ():
        rows.append(f"entry call\t{src}:{line}\t{name}\t{', '.join(entries)}\tthe function of whichever overlay is "
                    "loaded (OVERLAY_ENTRY_CALLS)")
    for src in sorted(f for f in res.files if f in d.main_views and several):
        rows.append(f"view\t{src}\t{d.area_words(d.view(src))}")
    for name in sorted(res.collisions, key=lambda n: (d.address_of(n), n)):
        pairs = ", ".join(f"overlays {a} and {b}" for a, b in sorted(res.collisions[name]))
        at = ", ".join(f"{src}:{line}" for src, line in sorted(res.collision_uses[name]))
        rows.append(f"collision\t{name}\t0x{d.address_of(name):08X}: {pairs}\t{at}")
    for name in sorted(res.overlay_data, key=lambda n: (d.address_of(n), n)):
        addr = d.address_of(name)
        # what the overlays have there that the using files see (a file of MAIN_VIEWS sees only its view's)
        seen = {ov for src in res.overlay_data[name] for ov in d.sees(d.view(src))}
        here = d.at_address(addr, seen) or "below the program's overlays"
        also = sorted(d.users.get(name, set()) - {"main"})
        rows.append(f"overlay data\t{name}\t0x{addr:08X}: {here}\t{', '.join(sorted(res.overlay_data[name]))}\t"
                    f"{'also used by files of ' + ', '.join(also) if also else 'used by no file of an overlay'}")
    for k, v in sorted(res.tables.items()):
        rows.append(f"table\t{k}\t{plural(len(v), 'function')}\t{', '.join(sorted(v))}")
    by_label: dict[str, list[Word]] = defaultdict(list)
    for w in d.table_words:
        by_label[d.regions[0].piece(w.addr)[2]].append(w)
    for label in sorted(by_label):
        words = ", ".join(f"0x{w.addr:08X} {w.name or f'0x{w.value:08X}'}" for w in by_label[label])
        rows.append(f"overlay table\t{label}\t{plural(len(by_label[label]), 'word')}, not followed\t{words}")
    replaced = reached_from_replaced(d)
    for what, left in unfollowed(d, res).items():
        groups: dict[str, list[str]] = defaultdict(list)
        lost: dict[str, int] = defaultdict(int)
        for w, label, fns in left:
            groups[label or "no label"] += fns
            lost[label or "no label"] += w.addr not in replaced
        for label in sorted(groups):
            users = sorted(src for src in d.units if any(n == label for n, _ in d.uses(src)))
            count = f"{len(groups[label])} function address{'es' * (len(groups[label]) != 1)}"
            why = f"{lost[label]} of them reached by nothing (an error)" if lost[label] else \
                "all reached from data that replaced files use"
            rows.append(f"not followed\t{label}\t{what}, {count}; used by {', '.join(users) or 'no file'}; {why}\t"
                        f"{', '.join(sorted(set(groups[label])))}")
    for kind in sorted(res.other):
        names = sorted(res.other[kind])
        rows.append(f"{_KIND_WORDS.get(kind, kind)}\t{plural(len(names), 'name')}\t{', '.join(names)}")
    return "".join(r + "\n" for r in rows)


def explain(d: Decomp, res: Result, path: str) -> bool:
    """--explain: prints how the walk reached a file, from the file back to a root. Returns whether it was reached."""
    path = path[2:] if path.startswith("./") else path
    f = path if path.startswith("src/") else f"src/{path}"
    if f not in res.why:
        print(f"{f}: not reached", file=sys.stderr)
        return False
    chain = []
    g = f
    while g in res.why and res.why[g][0] != "root":
        frm, line, how = res.why[g]
        chain.append(f"{g}  <-  {frm}:{line} uses {how}")
        g = frm
    chain.append(f"{g}  <-  root {res.why[g][2]}")
    if f not in res.files:
        chain.append(f"(not in the list: {f} is {d.class_words(f)})")
    print("\n".join(chain))
    return True


def depends(d: Decomp) -> list[Path]:
    """--depends: the files the list depends on, for CMake's CMAKE_CONFIGURE_DEPENDS: every file the tool read (each
    C file of build.json, the headers it includes, the data, build.json, build/game.ld, docs/sdk_functions.md) and
    the tool itself. A change to any of them can change the list."""
    return sorted(p for p in d.files_read | {Path(__file__).resolve()} if p.exists())


def write_if_changed(path: Path, text: str) -> None:
    """Writes a file only when its text changes, so that a build system watching it does not run again for nothing."""
    if not path.exists() or path.read_text(encoding="utf-8") != text:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")


# =====================================================================================================================
# --self-test: the negative controls
#
# Each control copies the inputs into a temporary folder, changes the copy in one way that must make the tool fail,
# runs the tool on the copy as a separate program (as a build system does) and checks how it fails. Without the tool's
# checks each change would only make the list shorter or wrong, with no error. The self-test also checks that the
# changes meant to cut files off the list really do, and that the unchanged copy follows both tables in full. It gets
# the facts it compares with by reading the files itself, not through the tool's own readers, so that a fault there
# cannot hide itself: where a file uses a name (lines_using), and which functions a table holds (table_functions).
# Two controls prove the tool's reading of include/port_decls.h: a PC-only name declared there alone, and used in one
# file, resolves; with that reading left out, the same use is an error.
# =====================================================================================================================

# Another name of a function, kept as a build.json symbol at the function's address, and the file that calls the
# function by that name (D_800DEDE0 is func_800DEDE0 of overlay 4). Removed, the call names nothing.
ALIAS_CONTROL = ("D_800DEDE0", "src/ovl4/func_800DE58C.c")
# A table of function addresses in overlay 4's data, and the file that calls through it. Removed, the use names nothing.
TABLE_CONTROL = ("D_80145A10", "src/ovl4/func_800F03F0.c")
# A table of function addresses in overlay 4's data, and how far into it (in bytes) the control adds a label.
SPLIT_CONTROL = ("D_80144CF0", 0x10)
# A table of function addresses in overlay 4's data that has empty entries (words that are 0). The control adds a
# label just after the first empty entry that a function address follows: the check of runs of function addresses
# cannot see that label, and the words after it must stop the tool because nothing reaches them.
GAP_CONTROL = "D_80144CF0"
# A name that only the PC has, which the control declares in include/port_decls.h alone, and the file (a root's, so
# always listed) that the control makes use it. Found only by the tool's own reading of port_decls.h: common.h
# includes that header, but the C reader keeps no declaration of a header. The controls below add their uses to the
# same file.
PC_ONLY_CONTROL = ("port_filelist_pc_only", "src/main/func_80001340.c")
# A function of overlay 1 by its own name: the one that runs the second slot's first entry. The developer program does
# not have overlay 1. (Not overlay 1's entry func_800D9960_ovl1: STAND_INS lists that one for the set match.)
OUTSIDE_CONTROL = "func_800DA0B0_ovl1"
# A build.json symbol that is another name of an overlay 1 function (func_800E74B8_ovl1). Overlay 4, which the
# developer program has at that address, has the middle of a function there.
OUTSIDE_ADDRESS_CONTROL = "func_800E74B8"
# A data name of another overlay at an address inside overlay 4's code (D_800F2954 is overlay 1's data; files of
# overlays 1, 2 and 3 use it), and a file of overlay 4 that is always listed (the entry's), which the control makes use
# it: the name is not overlay 4's own.
FOREIGN_DATA_CONTROL = ("D_800F2954", "src/ovl4/func_800D9960.c")
# A build.json symbol func_... at the start of an overlay 3 function, at an address that lies in overlay 4's data:
# the name is overlay 3's function, not overlay 4's data.
FOREIGN_FUNCTION_CONTROL = "func_80144FE0"
# A label of the overlay table in the main program's data, and the address of one of its words: the control starts a
# new label at that word, so that the word and those after it lie in a label that OVERLAY_TABLE_LABELS does not name.
OVERLAY_TABLE_CONTROL = ("D_80052DB0", 0x80052DCC)
# The controls of the set "boot" (all five overlays). They run with --roots-only, and the tool gives errors on the
# decompilation itself there (its collisions, for one): each control must give those and exactly the new ones it plants.
# - Another name of a function, kept as a build.json symbol: func_800E74B8 is overlay 1's func_800E74B8_ovl1. The
#   main program's func_8000ABC8 called it by that name until step 16's wave B1, whose PC code names
#   func_800E74B8_ovl1, so the control first adds a call of func_800E74B8 to that file. Removed, the call names nothing.
BOOT_ALIAS_CONTROL = ("func_800E74B8", "src/main/func_8000ABC8.c")
# A file of the main program that MAIN_VIEWS has see overlay 1, and the wrong overlay the control gives it instead
# (--main-view): each use of an overlay 1 name there (func_800E74B8_ovl1 among them) must then be an error.
BOOT_VIEW_CONTROL = ("src/main/func_8000ABC8.c", (4,), "func_800E74B8_ovl1")
# A file of the main program that MAIN_VIEWS has see overlay 4, and a name it calls where overlays 1 and 4 both have
# a function. Taken out of MAIN_VIEWS, the call is an error, not a silent choice of one of them.
BOOT_AMBIGUOUS_CONTROL = ("src/main/func_8001BDDC.c", "func_800EE640")
# A file of overlay 3 (its entry's, always listed), to which the control adds a use of a name that only files of
# overlay 2 use, in overlay 2's data (the self-test picks the name): a collision at that use and at overlay 2's uses.
BOOT_COLLISION_CONTROL = ("src/ovl3/func_80106760_ovl3.c", 2)
# A function of overlay 3 by its own name, and a file of overlay 2 (its entry's) that the control makes call it:
# overlays 2 and 3 are never in memory together.
BOOT_FOREIGN_CONTROL = ("func_80108B10_ovl3", "src/ovl2/func_80106760_ovl2.c")
# A call of OVERLAY_ENTRY_CALLS that the control takes out (--drop-entry-call): then overlays 2, 3 and 5 each have a
# function at the address it calls, and the call is an error, and so is each marked name with which the file's PC code
# chooses one overlay's function there (func_8010677C_ovl3 and func_8010677C_ovl5), which only an entry call allows.
BOOT_ENTRY_CONTROL = ("src/ovl1/func_800DA26C_ovl1.c", "func_8010677C_ovl2")
# A file of the main program that MAIN_VIEWS has see overlay 1, taken out of MAIN_VIEWS, and one of the data names it
# uses in overlay 1's BSS, where overlay 4 has its code: each use of such a name is then an error.
BOOT_DATA_VIEW_CONTROL = ("src/main/func_8000ABC8.c", "D_80104D28")
# A symbol of NOT_LABELS, and a file of its overlay to which the control adds a use of it: the tool must stop.
BOOT_NOT_LABEL_CONTROL = ("D_8014710C", "src/ovl5/func_801077D8_ovl5.c")
# An overlay and the word of its row in the overlay table that the control changes in the copy's asm/data (word 1,
# where the overlay ends in the ROM): the row no longer agrees with build.json, and the tool must stop.
BOOT_ROW_CONTROL = (3, 1)
# A table of function addresses in overlay 5's data, and how far into it (in bytes) the control adds a label.
BOOT_SPLIT_CONTROL = ("D_80147108", 0x14)
# How many copies of the tool --self-test runs at the same time.
SELF_TEST_JOBS = 2
# The option that leaves the reading of port_decls.h out, for the control that proves it is needed. --help does not
# show it.
SKIP_PORT_DECLS = "--skip-port-decls"
# The option that changes MAIN_VIEWS, for the controls of the set "boot". --help does not show it.
MAIN_VIEW_OPTION = "--main-view"
# The option that takes a call out of OVERLAY_ENTRY_CALLS, for a control of the set "boot". --help does not show it.
DROP_ENTRY_CALL_OPTION = "--drop-entry-call"

# An error line that names a file and a line: "src/x.c:12: error: 'name' ..."
_LOCATED_ERROR = re.compile(r"^(?P<file>[^\s:]+):(?P<line>\d+): error: '(?P<name>[^']*)'")


def lines_using(text: str, name: str) -> set[int]:
    """The lines of a C file on which `name` stands inside braces (a function body or an initialiser), with comments
    and string literals left out. The self-test finds a file's use of a name with this plain text search, not with the
    tool's C reader, so a fault in the reader cannot hide itself. It searches each copy afresh, so an edit that moves
    the line does not break the control."""
    def blank(m: re.Match) -> str:
        return re.sub(r"[^\n]", " ", m.group())
    code = re.sub(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\\n])*\"|'(?:\\.|[^'\\\n])*'", blank, text, flags=re.S)
    found: set[int] = set()
    depth = 0
    for number, line in enumerate(code.split("\n"), 1):
        for m in re.finditer(r"[{}]|\b" + re.escape(name) + r"\b", line):
            if m.group() == "{":
                depth += 1
            elif m.group() == "}":
                depth -= 1
            elif depth > 0:
                found.add(number)
    return found


def edit_symbols(copy: Path, remove: str | None = None, add: tuple[str, int, str] | None = None) -> None:
    """Changes the symbols of a copy in build.json and build/game.ld alike, as build.py would write them: removes the
    symbol `remove`, or adds `add` = (name, address, the symbol after which game.ld gets the new line)."""
    path = copy / "build.json"
    build = json.loads(path.read_text(encoding="utf-8"))
    ld_path = copy / "build" / "game.ld"
    ld = ld_path.read_text(encoding="utf-8") if ld_path.exists() else None
    if remove is not None:
        if remove not in build["symbols"]:
            raise InputError(f"build.json has no symbol {remove}")
        del build["symbols"][remove]
        if ld is not None:
            ld, n = re.subn(rf"^{re.escape(remove)} = 0x[0-9A-Fa-f]+;\n", "", ld, flags=re.M)
            if n != 1:
                raise InputError(f"build/game.ld defines {remove} {n} times")
    if add is not None:
        name, addr, after = add
        if name in build["symbols"]:
            raise InputError(f"build.json has a symbol {name} already")
        build["symbols"][name] = addr
        if ld is not None:
            ld, n = re.subn(rf"^({re.escape(after)} = 0x[0-9A-Fa-f]+;\n)", rf"\g<1>{name} = 0x{addr:08X};\n", ld,
                            flags=re.M)
            if n != 1:
                raise InputError(f"build/game.ld defines {after} {n} times")
    path.write_text(json.dumps(build, indent=1), encoding="utf-8")
    if ld is not None:
        ld_path.write_text(ld, encoding="utf-8")


def add_use(copy: Path, file: str, name: str, call: bool) -> None:
    """Adds to the end of a C file of the copy a function that uses `name`: it calls it, or assigns to it."""
    src = copy / file
    use = f"{name}();" if call else f"{name} = 1;"
    src.write_text(src.read_text(encoding="latin-1") + f"\nvoid {name}_user(void) {{\n    {use}\n}}\n",
                   encoding="latin-1")


def overlay_word(root: Path, ov: int, addr: int) -> int | None:
    """The 32-bit word at addr in the data of overlay `ov`, read straight from build.json and the data's bytes."""
    for s in json.loads((root / "build.json").read_text(encoding="utf-8"))["segments"]:
        if s.get("overlay") == ov and s.get("incbin") and "vram" in s and s["vram"] <= addr < s["vram"] + s["end"] \
                - s["start"] - 3:
            return struct.unpack_from(">I", (root / s["incbin"]).read_bytes(), addr - s["vram"])[0]
    return None


def change_word(copy: Path, where: str) -> None:
    """In the copy's asm/data, adds 4 to the number of the .word line at `where` ("asm/data/x.s:12"), a line that holds
    one number."""
    file, line = where.rsplit(":", 1)
    path = copy / file
    lines = path.read_text(encoding="latin-1").split("\n")
    m = re.match(r"(.*\.word\s+)0x([0-9A-Fa-f]{1,8})(\s*)$", lines[int(line) - 1])
    if not m:
        raise InputError(f"{where} is not a .word line with one number")
    lines[int(line) - 1] = f"{m.group(1)}0x{(int(m.group(2), 16) + 4) & 0xFFFFFFFF:08X}{m.group(3)}"
    path.write_text("\n".join(lines), encoding="latin-1")


def add_pc_only_name(copy: Path) -> None:
    """Declares the name of PC_ONLY_CONTROL in the copy's include/port_decls.h, just before its closing #endif, and adds
    to the end of the control's C file a function that assigns to it. Nothing else declares the name."""
    name, file = PC_ONLY_CONTROL
    decls = copy / "include" / "port_decls.h"
    text = decls.read_text(encoding="latin-1")
    end = "#endif /* PORT_DECLS_H */"
    if text.count(end) != 1:
        raise InputError(f"include/port_decls.h does not have the line '{end}' once")
    decls.write_text(text.replace(end, f"extern s32 {name}; /* the self-test's PC-only name */\n{end}"),
                     encoding="latin-1")
    add_use(copy, file, name, call=False)


def split_asm_label(copy: Path, file: str, label: str, addr: int) -> None:
    """In a data file of the copy's asm/data, ends the label `label` before the .word line at `addr` and starts a new
    label there, named after the address."""
    path = copy / file
    text = path.read_text(encoding="latin-1")
    line = re.compile(rf"^([ \t]*/\* [0-9A-F]+ {addr:08X} [0-9A-F]{{8}} \*/ \.word )", re.M)
    if len(line.findall(text)) != 1:
        raise InputError(f"{file} does not have one .word line at {addr:08X}")
    path.write_text(line.sub(rf"enddlabel {label}\n\ndlabel D_{addr:08X}\n\g<1>", text), encoding="latin-1")


def break_sdk_rows(copy: Path) -> list[int]:
    """In the copy's docs/sdk_functions.md, takes the backquotes off the name in the first row of the table "The
    functions", cuts the closing bracket off the library of the second row, and takes the leading "| " off the third.
    Returns the numbers of the three lines. Found with a plain text search, not with the tool's reader."""
    path = copy / "docs" / "sdk_functions.md"
    lines = path.read_text(encoding="utf-8").split("\n")
    if "## The functions" not in lines:
        raise InputError("docs/sdk_functions.md has no line '## The functions'")
    start = lines.index("## The functions")
    rows = [k for k in range(start, len(lines)) if re.match(r"\| [0-9A-F]{8} \| `", lines[k])][:3]
    if len(rows) != 3:
        raise InputError("docs/sdk_functions.md: the table 'The functions' has fewer than three rows")
    first, second, third = rows
    lines[first] = re.sub(r"`([^`]+)`", r"\1", lines[first], count=1)
    cells = lines[second].split("|")
    cells[4] = f" {cells[4].strip()[:-1]} "
    lines[second] = "|".join(cells)
    lines[third] = lines[third][2:]
    path.write_text("\n".join(lines), encoding="utf-8")
    return [first + 1, second + 1, third + 1]


def drop_sdk_row(copy: Path) -> str:
    """In the copy's docs/sdk_functions.md, takes the last row of the table "The functions" out whose name the port's
    choices do not name (so that only the count can tell). Returns the name in that row. Found with a plain text
    search, not with the tool's reader."""
    path = copy / "docs" / "sdk_functions.md"
    lines = path.read_text(encoding="utf-8").split("\n")
    if "## The functions" not in lines:
        raise InputError("docs/sdk_functions.md has no line '## The functions'")
    start = lines.index("## The functions")
    named = KEEP_SDK_FUNCTIONS | SDK_ROWS_THAT_ARE_GAME | set(REPLACED_GAME_FILES)
    rows = [(k, m.group(1)) for k in range(start, len(lines))
            if (m := re.match(r"\| [0-9A-F]{8} \| `([^`]+)`", lines[k])) and m.group(1) not in named]
    if not rows:
        raise InputError("docs/sdk_functions.md: the table 'The functions' has no row that the choices do not name")
    k, name = rows[-1]
    del lines[k]
    path.write_text("\n".join(lines), encoding="utf-8")
    return name


def located_errors(copy: Path, status: int, errors: list[str], name: str, file: str) -> str | None:
    """Part of the check of several controls: exit status 1, and every error names `name` in `file`, on a line where
    the file uses it. Returns what is wrong, or None."""
    uses = lines_using((copy / file).read_text(encoding="utf-8", errors="replace"), name)
    if not uses:
        return f"{file} does not use {name} inside a function, so the control no longer fits the decompilation"
    if status != 1:
        return f"exit status {status}, expected 1"
    if not errors:
        return "no error line"
    for e in errors:
        m = _LOCATED_ERROR.match(e)
        if not m or m.group("file") != file or m.group("name") != name or int(m.group("line")) not in uses:
            return f"expected only errors naming '{name}' at {file}:{'/'.join(map(str, sorted(uses)))}, got: {e}"
    return None


def table_words(root: Path, label: str, overlays: tuple[int, ...]) -> list[tuple[int, int, tuple[str, str] | None]]:
    """The 32-bit words of the data of `label` in the data of one of `overlays`, from the label up to the next
    build.json symbol: (address, value, (function, C file) when the value is the address where a function of the main
    program or of `overlays` starts). A symbol at the start of another overlay's function does not end the table: it
    is that function's name. Read here straight from build.json and the data's bytes, not with the tool's own
    reader."""
    build = json.loads((root / "build.json").read_text(encoding="utf-8"))
    overlay = {s["name"]: s.get("overlay") for s in build["segments"]}
    starts: dict[int, tuple[str, str]] = {}
    foreign: set[int] = set()
    for fn in build["functions"]:
        if overlay[fn["seg"]] is None or overlay[fn["seg"]] in overlays:
            starts.setdefault(fn["vram"], (fn["name"], fn.get("c") or f"src/{fn['seg']}/{fn['name']}.c"))
        else:
            foreign.add(fn["vram"])
    addr = build["symbols"].get(label)
    for s in build["segments"]:
        if addr is None or s["kind"] != "raw" or s.get("overlay") not in overlays or not s.get("incbin"):
            continue
        blob = (root / s["incbin"]).read_bytes()
        base, end = s["vram"], s["vram"] + len(blob)
        if base <= addr < end:
            stop = min([a for a in build["symbols"].values() if addr < a < end and a not in foreign] + [end])
            first = addr + (base - addr) % 4      # the tool reads the words that start a multiple of 4 from the base
            words = [(a, struct.unpack_from(">I", blob, a - base)[0]) for a in range(first, stop - 3, 4)]
            return [(a, w, starts.get(w)) for a, w in words]
    return []


def table_functions(root: Path, label: str, overlays: tuple[int, ...]) -> dict[str, str]:
    """The functions whose start addresses stand in the data of `label` (table_words()), as name -> C file."""
    return dict(fn for _, _, fn in table_words(root, label, overlays) if fn)


def gap_address(root: Path, label: str, overlays: tuple[int, ...]) -> int | None:
    """The address of the first word of the table `label` that holds a function's address and follows a word that is
    0, an empty entry; None when the table has no such word."""
    words = table_words(root, label, overlays)
    return next((a for (_, prev, _), (a, _, fn) in zip(words, words[1:]) if prev == 0 and fn), None)


def boot_controls(tree: Path) -> int | tuple[list[Path], set[str], list[str], list]:
    """The controls of the set "boot": (the files to copy, the error lines of the decompilation itself, its list, the
    controls as self_test() runs them), or the exit status when they cannot be set up. Each control's check compares
    with the decompilation's own errors and list (--roots-only)."""
    overlays = tuple(SET_OVERLAYS["boot"])
    try:
        d, res = find_files(tree, list(SETS["boot"]), {}, True, overlays)
    except InputError as exc:
        print(f"self-test: the tool cannot run on {tree} for the set boot: {exc}")
        return 2
    status, lines = problems(d, res)
    base = {e for e in lines if e.startswith("error: ") or _LOCATED_ERROR.match(e)}
    if status == 2:
        print(f"self-test: the tool stops on {tree} for the set boot (exit status 2), and its controls need a "
              "decompilation on which it gives a list:")
        print("".join(f"    {e}\n" for e in sorted(base)), end="")
        return 2
    alias, alias_file = BOOT_ALIAS_CONTROL
    view_file, view_wrong, view_name = BOOT_VIEW_CONTROL
    amb_file, amb_name = BOOT_AMBIGUOUS_CONTROL
    coll_file, coll_ov = BOOT_COLLISION_CONTROL
    foreign, foreign_file = BOOT_FOREIGN_CONTROL
    entry_file, entry_name = BOOT_ENTRY_CONTROL
    dview_file, dview_name = BOOT_DATA_VIEW_CONTROL
    nl_name, nl_file = BOOT_NOT_LABEL_CONTROL
    row_ov, row_word = BOOT_ROW_CONTROL
    split_table, split_offset = BOOT_SPLIT_CONTROL
    # the name of the collision control: used by files of overlay coll_ov alone, in its data, the lowest such address
    lo, hi = d.ovl_code[coll_ov][1], d.ovl_span[coll_ov][1]
    only = {f"overlay {coll_ov}"}
    names = sorted((a, n) for n, a in d.symbols.items()
                   if lo <= a < hi and d.users.get(n) == only and d.text_users.get(n) == only)
    coll_name = names[0][1] if names else None
    unfit = [f"the decompilation's own list (set boot) does not have {f}"
             for f in (alias_file, view_file, amb_file, coll_file, foreign_file) if f not in res.files]
    unfit += [f"{alias} is not a build.json symbol at the start of a function of overlay 1 only"] \
        if alias in d.func_src or \
        sorted(d.overlay(d.func_seg[n]) for n in d.at_vram.get(d.symbols.get(alias, -1), ())) != [1] else []
    unfit += [f"{view_file} is not in MAIN_VIEWS"] if view_file not in MAIN_VIEWS else []
    unfit += [f"{amb_file} is not in MAIN_VIEWS"] if amb_file not in MAIN_VIEWS else []
    unfit += [f"{amb_name} is not where functions of overlays 1 and 4 start"] \
        if amb_name not in d.func_vram or sorted(d.overlay(d.func_seg[n]) for n in d.at_vram[d.func_vram[amb_name]]) \
        != [1, 4] else []
    unfit += [f"overlay {coll_ov}'s data has no name that only its files use"] if coll_name is None else []
    unfit += [f"{foreign} is not a function of overlay 3"] \
        if foreign not in d.func_seg or d.overlay(d.func_seg[foreign]) != 3 else []
    unfit += [f"{foreign_file} is not a file of overlay 2"] if d.area(foreign_file) != "overlay 2" else []
    unfit += [f"({entry_file}, {entry_name}) is not a call of OVERLAY_ENTRY_CALLS"] \
        if (entry_file, entry_name) not in OVERLAY_ENTRY_CALLS else []
    unfit += [f"{dview_file} is not in MAIN_VIEWS, or {dview_name} does not lie in overlay 1's BSS and overlay 4's "
              "code"] \
        if dview_file not in MAIN_VIEWS or dview_name not in d.symbols \
        or d.in_memory(d.symbols[dview_name]) != [1, 4] else []
    unfit += [f"{nl_name} is not a symbol of NOT_LABELS in the data of {nl_file}'s overlay"] \
        if nl_name not in NOT_LABELS or d.area(nl_file) == "?" or not any(
            r.area == d.area(nl_file) and r.base <= d.symbols.get(nl_name, 0) < r.end for r in d.regions) else []
    row_label = OVERLAY_TABLE_ROWS.get(row_ov, "")
    row_line = d.regions[0].words[d.regions[0].addrs.index(d.symbols[row_label] + 4 * row_word)].where \
        if d.symbols.get(row_label, -1) + 4 * row_word in d.regions[0].addrs else None
    unfit += [f"overlay {row_ov}'s row has no .word line for its word {row_word}"] if row_line is None else []
    split_at = d.symbols.get(split_table, 0) + split_offset
    split_label = f"D_{split_at:08X}"
    starts5 = {f["vram"] for f in json.loads((tree / "build.json").read_text(encoding="utf-8"))["functions"]
               if f["seg"] == "ovl5"}
    unfit += [f"{split_table} is not a table of overlay 5 with function addresses on both sides of "
              f"+{split_offset:#x}"] \
        if split_label in d.symbols or any(overlay_word(tree, 5, a) not in starts5 for a in (split_at - 4, split_at)) \
        else []
    if unfit:
        print("self-test FAILED: the controls of the set boot no longer fit the decompilation: " + "; ".join(unfit))
        return 1
    coll_uses = {(src, line) for src, line in d.used_at[coll_name]}

    def new(errors: list[str]) -> list[str]:
        return [e for e in errors if e not in base]

    def same(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if set(errors) != base:
            return f"other errors than on the decompilation itself: {sorted(set(errors) ^ base)[:3]}"
        return None if files == res.files and status == (1 if base else 0) else \
            f"exit status {status} and {len(files)} files listed, not as on the decompilation itself"

    def located(name: str, file: str, says: str) -> Callable[[Path, int, list[str], list[str], str], str | None]:
        """New errors only at the uses of `name` in `file`, each saying `says`, and no file more than the
        decompilation's own list."""
        def check(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
            fresh = new(errors)
            why = located_errors(copy, status, fresh, name, file)
            if why is None and any(says not in e for e in fresh):
                why = f"an error does not say '{says}': {next(e for e in fresh if says not in e)}"
            if why is None and not set(files) <= set(res.files):
                why = "the list holds files that the decompilation's own list does not"
            return why
        return check

    def wrong_view(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        fresh = new(errors)
        if status != 1 or not fresh:
            return f"exit status {status} and {len(fresh)} new errors, expected 1 and errors in {view_file}"
        text = (copy / view_file).read_text(encoding="utf-8", errors="replace")
        for e in fresh:
            m = _LOCATED_ERROR.match(e)
            if not m or m.group("file") != view_file or int(m.group("line")) not in lines_using(text, m.group("name")):
                return f"expected only errors at uses of names in {view_file}, got: {e}"
        if not any(_LOCATED_ERROR.match(e).group("name") == view_name for e in fresh):
            return f"no error names {view_name}"
        return None

    def entry_dropped(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        """New errors only at the uses, in entry_file, of entry_name and of the marked names at its address (the
        overlays' functions that the PC code chooses among), each saying that the tool does not choose; one of them at
        entry_name itself."""
        fresh = new(errors)
        same_address = re.compile(re.escape(entry_name.rsplit("_ovl", 1)[0]) + r"_ovl\d")
        text = (copy / entry_file).read_text(encoding="utf-8", errors="replace")
        for e in fresh:
            m = _LOCATED_ERROR.match(e)
            if not m or m.group("file") != entry_file or not same_address.fullmatch(m.group("name")) \
                    or int(m.group("line")) not in lines_using(text, m.group("name")) \
                    or "the tool does not choose" not in e:
                return f"expected only errors at the names of {entry_name}'s address in {entry_file}, got: {e}"
        if not any(_LOCATED_ERROR.match(e).group("name") == entry_name for e in fresh):
            return f"no error names {entry_name}"
        return None

    def collision(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        fresh = new(errors)
        planted = lines_using((copy / coll_file).read_text(encoding="utf-8", errors="replace"), coll_name)
        want = coll_uses | {(coll_file, line) for line in planted}
        got = set()
        for e in fresh:
            m = _LOCATED_ERROR.match(e)
            if not m or m.group("name") != coll_name or "a collision" not in e:
                return f"expected only collision errors naming {coll_name}, got: {e}"
            got.add((m.group("file"), int(m.group("line"))))
        if status != 1 or got != want:
            return (f"exit status {status}; expected a collision error at each of "
                    f"{', '.join(f'{f}:{n}' for f, n in sorted(want))}, got them at "
                    f"{', '.join(f'{f}:{n}' for f, n in sorted(got)) or 'none'}")
        return None

    def in_file(file: str, says: str, must: str) -> Callable[[Path, int, list[str], list[str], str], str | None]:
        """New errors only at uses of names in `file`, each saying `says`, one of them naming `must`."""
        def check(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
            fresh = new(errors)
            if status != 1 or not fresh:
                return f"exit status {status} and {len(fresh)} new errors, expected 1 and errors in {file}"
            text = (copy / file).read_text(encoding="utf-8", errors="replace")
            for e in fresh:
                m = _LOCATED_ERROR.match(e)
                if not m or m.group("file") != file or says not in e \
                        or int(m.group("line")) not in lines_using(text, m.group("name")):
                    return f"expected only errors at uses of names in {file} that say '{says}', got: {e}"
            return None if any(_LOCATED_ERROR.match(e).group("name") == must for e in fresh) else \
                f"no error names {must}"
        return check

    def stops(text: str) -> Callable[[Path, int, list[str], list[str], str], str | None]:
        """Exit status 2, with one new error, which holds `text` (on its own line or on the lines under it)."""
        def check(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
            fresh = new(errors)
            lines = err.splitlines()
            at = lines.index(fresh[0]) if len(fresh) == 1 else 0
            block = [fresh[0]] + list(itertools.takewhile(lambda x: x.startswith("    "), lines[at + 1:])) \
                if len(fresh) == 1 else []
            return None if status == 2 and any(text in x for x in block) else \
                f"exit status {status} and the new errors {fresh[:3]}, expected 2 and one error with '{text}'"
        return check

    crossing = f"a run of function addresses goes on from {split_table} into {split_label};"

    def split(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        fresh = new(errors)
        if status != 2 or not any(crossing in e for e in fresh):
            return f"exit status {status}, expected 2 and the error '... {crossing} ...'"
        bad = [e for e in fresh if crossing not in e and not (e.startswith("error: ") and f" in {split_label} hold"
                                                              in e and "nothing reaches them" in e)]
        return f"expected no other new error than that and that nothing reaches the words of {split_label}, got: " \
               f"{bad[0]}" if bad else None

    controls = [
        ("set boot: the copy unchanged: the same list and the same errors as the decompilation itself",
         {"set": "boot"}, same),
        (f"set boot: {alias} removed from build.json and build/game.ld: an error at its use in {alias_file}",
         {"set": "boot", "remove": alias, "use_call": (alias_file, alias)},
         located(alias, alias_file, "names nothing")),
        (f"set boot: {view_file} given overlay {' and '.join(map(str, view_wrong))} instead of MAIN_VIEWS's "
         f"overlay {' and '.join(map(str, MAIN_VIEWS[view_file]))} ({MAIN_VIEW_OPTION}): an error at each use of an "
         f"overlay 1 name there, {view_name} among them",
         {"set": "boot", "args": [MAIN_VIEW_OPTION, f"{view_file}={','.join(map(str, view_wrong))}"]}, wrong_view),
        (f"set boot: {amb_file} taken out of MAIN_VIEWS: an error at its call of {amb_name}, where overlays 1 and 4 "
         "both have a function", {"set": "boot", "args": [MAIN_VIEW_OPTION, f"{amb_file}="]},
         located(amb_name, amb_file, "the tool does not choose")),
        (f"set boot: {coll_name}, a name in overlay {coll_ov}'s data that only its files use, used in {coll_file} of "
         f"overlay 3: a collision at that use and at each of overlay {coll_ov}'s {len(coll_uses)}",
         {"set": "boot", "use_in": (coll_file, coll_name, False)}, collision),
        (f"set boot: a call of {foreign}, a function of overlay 3, added to {foreign_file} of overlay 2: an error at "
         "that call", {"set": "boot", "use_call": (foreign_file, foreign)},
         located(foreign, foreign_file, "never in memory together with overlay 2")),
        (f"set boot: the call of {entry_name} in {entry_file} taken out of OVERLAY_ENTRY_CALLS "
         f"({DROP_ENTRY_CALL_OPTION}): an error at that call, where overlays 2, 3 and 5 each have a function, and at "
         "the marked names with which its PC code chooses one of them",
         {"set": "boot", "args": [DROP_ENTRY_CALL_OPTION, f"{entry_file}:{entry_name}"]},
         entry_dropped),
        (f"set boot: {dview_file} taken out of MAIN_VIEWS: an error at each use of its names in overlay 1's BSS, where "
         f"overlay 4 has its code ({dview_name} among them)",
         {"set": "boot", "args": [MAIN_VIEW_OPTION, f"{dview_file}="]},
         in_file(dview_file, "the tool does not choose", dview_name)),
        (f"set boot: {nl_name}, a symbol of NOT_LABELS, used in {nl_file}: the tool stops and names the file",
         {"set": "boot", "use_in": (nl_file, nl_name, False)}, stops(f"NOT_LABELS: {nl_name} (0x")),
        (f"set boot: word {row_word} of overlay {row_ov}'s row {row_label} in the overlay table changed in the copy "
         f"({row_line}): the tool stops, because the row no longer agrees with build.json",
         {"set": "boot", "row_word": (row_line, )},
         stops(f"the overlay table's row {row_label} for overlay {row_ov} does not agree with build.json: word "
               f"{row_word} (")),
        (f"set boot: {split_label} added {split_offset:#x} bytes into the table {split_table} of overlay 5's data: the "
         "error that a label splits a table", {"set": "boot", "add": (split_label, split_at, split_table)}, split),
    ]
    return sorted(d.files_read), base, res.files, controls


def self_test(tree: Path) -> int:
    """Runs the negative controls on copies of the inputs in a temporary folder and prints how each behaved. Returns
    the exit status: 0 when every control behaved as expected, 1 otherwise, 2 when the tool cannot run on the
    decompilation itself. Never writes into `tree`."""
    overlays = tuple(SET_OVERLAYS["match"])
    try:
        # what the roots reach (--roots-only), with the set's stand-ins, as the controls' runs of the tool have them
        stand_ins = STAND_INS["match"]
        d, res = find_files(tree, list(SETS["match"]), {}, True, overlays, stand_ins=stand_ins)
        full = find_files(tree, list(SETS["match"]), {}, True, overlays, tuple(SET_WHOLE_OVERLAYS["match"]),
                          stand_ins=stand_ins)[1]
    except InputError as exc:
        print(f"self-test: the tool cannot run on {tree}: {exc}")
        return 2
    # SET_WHOLE_OVERLAYS: the full list is what the roots reach plus the added files, and holds every compiled file
    # of those overlays. The controls below test the walk, so they run with --roots-only.
    whole_files = {src for src in d.units if d.overlay(d.file_seg[src]) in SET_WHOLE_OVERLAYS["match"]
                   and d.file_class(src) in ("game", "keep-SDK")}
    if not (set(full.files) >= set(res.files) | whole_files and set(full.added) == whole_files - set(res.files)):
        print("self-test FAILED: with SET_WHOLE_OVERLAYS the list is not what the roots reach plus every other "
              "compiled file of those overlays")
        return 1
    print(f"whole overlays (SET_WHOLE_OVERLAYS): {len(full.files)} files listed, {len(res.files)} of them reached "
          f"from the roots and {len(full.added)} added; the controls run with --roots-only")
    tree_status, tree_errors = problems(d, res)
    if tree_status != 0:
        print(f"self-test: the tool fails on {tree} itself (exit status {tree_status}), and the controls need a "
              "decompilation on which it succeeds:")
        print("".join(f"    {e}\n" for e in tree_errors), end="")
        return 2
    alias, alias_file = ALIAS_CONTROL
    table, table_file = TABLE_CONTROL
    split_table, split_offset = SPLIT_CONTROL
    pc_only, control_file = PC_ONLY_CONTROL
    row_label, row_addr = OVERLAY_TABLE_CONTROL
    in_set = lambda n: d.overlay(d.func_seg[n]) is None or d.overlay(d.func_seg[n]) in overlays   # noqa: E731
    # What each control must cut off, found without the tool's C reader: the file of the function at the other name's
    # address (build.json), and the functions each table holds (its bytes).
    alias_target = sorted({d.func_src[n] for n in d.at_vram.get(d.symbols.get(alias, -1), ()) if in_set(n)})
    tables = {name: table_functions(tree, name, overlays) for name in (table, split_table)}
    gap_addr = gap_address(tree, GAP_CONTROL, overlays)
    unfit = [f"build.json has no symbol {name}" for name in (alias, table, split_table, GAP_CONTROL,
                                                             OUTSIDE_ADDRESS_CONTROL) if name not in d.symbols]
    unfit += [f"{GAP_CONTROL} has no empty entry that a function address follows"] if gap_addr is None else []
    unfit += [f"{alias} is not the address of a function of the main program or of the set's overlays"] \
        if not alias_target else []
    unfit += [f"{name} holds no function address" for name, funcs in tables.items() if not funcs]
    unfit += [f"the decompilation's own list does not have {f}" for f in alias_target + [control_file]
              if f not in res.files]
    unfit += [f"the decompilation already has the name {pc_only}"] if pc_only in d.port_decls or pc_only in d.symbols \
        or pc_only in d.global_funcs or pc_only in d.global_vars else []
    if OUTSIDE_CONTROL not in d.func_src or in_set(OUTSIDE_CONTROL) or OUTSIDE_CONTROL in STAND_INS["match"]:
        unfit.append(f"{OUTSIDE_CONTROL} is not a function of an overlay that the set does not have, or STAND_INS "
                     "lists it")
    at_other = d.at_vram.get(d.symbols.get(OUTSIDE_ADDRESS_CONTROL, -1), [])
    if not at_other or any(in_set(n) for n in at_other):
        unfit.append(f"{OUTSIDE_ADDRESS_CONTROL} is not another name of a function that only an overlay outside the "
                     "set has")
    if row_label not in OVERLAY_TABLE_LABELS or row_label not in d.asm_labels:
        unfit.append(f"{row_label} is not a label of OVERLAY_TABLE_LABELS in asm/data")
    foreign_data, foreign_file = FOREIGN_DATA_CONTROL
    foreign_at = d.symbols.get(foreign_data, -1)
    if not any(d.ovl_code[ov][0] <= foreign_at < d.ovl_code[ov][1] for ov in overlays) \
            or not d.users.get(foreign_data, set()) - {"main"} - {f"overlay {ov}" for ov in overlays} \
            or foreign_file not in res.files:
        unfit.append(f"{foreign_data} is not a name that files of other overlays use, inside the code of an overlay of "
                     f"the set, or {foreign_file} is not listed")
    foreign_fn = sorted(n for n in d.at_vram.get(d.symbols.get(FOREIGN_FUNCTION_CONTROL, -1), ()) if not in_set(n))
    if FOREIGN_FUNCTION_CONTROL in d.func_src or not foreign_fn \
            or d.region_at(d.symbols[FOREIGN_FUNCTION_CONTROL], "main") in (None, d.regions[0]):
        unfit.append(f"{FOREIGN_FUNCTION_CONTROL} is not another name of a function of an overlay outside the set, at "
                     "an address in the data of an overlay of the set")
    if unfit:
        print("self-test FAILED: the controls no longer fit the decompilation: " + "; ".join(unfit))
        return 1
    label_addr = d.symbols[split_table] + split_offset
    label = f"D_{label_addr:08X}"
    crossing = f"a run of function addresses goes on from {split_table} into {label};"
    gap_label = f"D_{gap_addr:08X}"
    gap_after = sorted({fn[1] for a, _, fn in table_words(tree, GAP_CONTROL, overlays) if fn and a >= gap_addr})
    row_file = d.asm_labels[row_label].rsplit(":", 1)[0]
    row_error = f"in the main program's data D_{row_addr:08X} "
    edited = "build.json and build/game.ld" if (tree / "build" / "game.ld").exists() else "build.json"

    def unchanged(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 0 or errors:
            return f"exit status {status}, expected 0 as on the decompilation itself"
        if files != res.files:
            return f"{len(files)} files listed, which differ from the {len(res.files)} of the decompilation itself"
        line = re.search(r"function addresses taken from data: (.*)", err)
        followed = {m.group(1): int(m.group(2)) for m in re.finditer(r"(\w+) \((\d+)\)", line.group(1) if line else "")}
        for name, funcs in tables.items():
            if followed.get(name) != len(funcs):
                return (f"the summary gives {name} {followed.get(name, 'no')} functions, but its data holds the "
                        f"addresses of {len(funcs)}")
        return None

    def cut_off(files: list[str], wanted: list[str], what: str) -> str | None:
        """The list of a control must be the decompilation's own list less some files, among them one of `wanted`."""
        if not set(files) < set(res.files):
            return "the list is not the decompilation's own list less some files"
        if not set(wanted) - set(files):
            return f"{what} is still listed, so the change did not cut it off"
        return None

    def alias_removed(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        return located_errors(copy, status, errors, alias, alias_file) or \
            cut_off(files, alias_target, f"{' and '.join(alias_target)}, which only the name {alias} reaches,")

    def unreached(e: str, name: str) -> bool:
        """An error that words of data holding function addresses in the data `name` are reached by nothing."""
        said = re.search(rf" in {re.escape(name)} holds? the address of a function ", e)
        return e.startswith("error: ") and said is not None and "nothing reaches them" in e

    def table_removed(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        # Without its symbol the table's words belong to the label before it, which only a file that the table alone
        # reached uses: the tool may also say that nothing reaches them.
        located = [e for e in errors if not (e.startswith("error: ") and "nothing reaches them" in e)]
        return located_errors(copy, status, located, table, table_file) or \
            cut_off(files, sorted(set(tables[table].values())), f"every file of the {len(tables[table])} functions "
                                                                 f"in {table}")

    def split(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 2:
            return f"exit status {status}, expected 2"
        if not any(e.startswith("error: ") and crossing in e for e in errors):
            return f"expected the error '... {crossing} ...'"
        bad = [e for e in errors if not (e.startswith("error: ") and crossing in e) and not unreached(e, label)]
        return f"expected no other error than that and that nothing reaches the words of {label}, got: {bad[0]}" \
            if bad else None

    def gap(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 1:
            return f"exit status {status}, expected 1"
        if not errors or any(not unreached(e, gap_label) for e in errors):
            return f"expected only the error that nothing reaches the function addresses in {gap_label}"
        return cut_off(files, gap_after, f"every file of the functions after {gap_label}")

    def only_error(text: str) -> Callable[[Path, int, list[str], list[str], str], str | None]:
        """The check of a control that must stop the tool with exit status 2 and errors that all hold `text`."""
        def check(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
            if status != 2:
                return f"exit status {status}, expected 2"
            if not errors or any(not (e.startswith("error: ") and text in e) for e in errors):
                return f"expected only the error '... {text} ...'"
            return None
        return check

    def same_list(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 0 or errors:
            return f"exit status {status}, expected 0: {pc_only} is declared in include/port_decls.h"
        if files != res.files:
            return f"{len(files)} files listed, which differ from the {len(res.files)} of the decompilation itself"
        return None

    def outside(name: str, file: str = control_file, says: str = "overlay 1") \
            -> Callable[[Path, int, list[str], list[str], str], str | None]:
        """The check of a control that makes `file` use a name of another overlay: exit status 1, an error at that
        use that says whose name it is, and the same list (the error is not a shorter list here, but a file that
        could not link)."""
        def check(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
            why = located_errors(copy, status, errors, name, file)
            if why is None and says not in errors[0]:
                why = f"the error does not say '{says}': {errors[0]}"
            if why is None and files != res.files:
                why = f"{len(files)} files listed, which differ from the {len(res.files)} of the decompilation itself"
            return why
        return check

    # The decompilation's own PC-only names: what its walk cannot name without the tool's reading of port_decls.h.
    # Left unread, they give errors of their own beside the control's name, and only those may.
    try:
        bare = find_files(tree, list(SETS["match"]), {}, False, overlays, stand_ins=STAND_INS["match"])[1]
        own_pc_only = {name for _, _, name in bare.unresolved}
    except InputError as exc:
        print(f"self-test: the tool cannot run on {tree} without its reading of include/port_decls.h: {exc}")
        return 2

    def pc_only_unread(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        mine = [e for e in errors if (m := _LOCATED_ERROR.match(e)) is not None and m.group("name") == pc_only]
        why = located_errors(copy, status, mine, pc_only, control_file)
        if why is not None:
            return why
        for e in errors:
            m = _LOCATED_ERROR.match(e)
            if e not in mine and (m is None or m.group("name") not in own_pc_only):
                return (f"expected errors naming only '{pc_only}' and the decompilation's own PC-only names "
                        f"({', '.join(sorted(own_pc_only)) or 'none'}), got: {e}")
        return None

    def sdk_rows(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 2:
            return f"exit status {status}, expected 2"
        found = sorted(int(m.group(1)) for e in errors if (m := re.match(r"error: docs/sdk_functions\.md:(\d+): ", e)))
        return None if found == sdk_lines and len(errors) == len(sdk_lines) else \
            f"expected one error at each of docs/sdk_functions.md:{' and :'.join(map(str, sdk_lines))}, got: {errors}"

    def sdk_count(copy: Path, status: int, files: list[str], errors: list[str], err: str) -> str | None:
        if status != 2:
            return f"exit status {status}, expected 2"
        return None if len(errors) == 1 and "SDK_TABLE_ROWS" in errors[0] and f"has {SDK_TABLE_ROWS - 1} rows" in \
            errors[0] else f"expected one error, about the count of rows against SDK_TABLE_ROWS, got: {errors}"

    table_sizes = " and ".join(f"{name} with {len(funcs)}" for name, funcs in tables.items())
    # (what the control does and must give, how it changes the copy, the check of the result)
    controls: list[tuple[str, dict, Callable[[Path, int, list[str], list[str], str], str | None]]] = [
        (f"the copy unchanged: the same list as the decompilation itself, and the tables {table_sizes} functions "
         "followed in full", {}, unchanged),
        (f"{alias} removed from {edited}: an error at its use in {alias_file}, and "
         f"{' and '.join(alias_target)} cut off", {"remove": alias}, alias_removed),
        (f"{table} removed from {edited}: an error at its use in {table_file}, and files of its functions cut off",
         {"remove": table}, table_removed),
        (f"{label} added {split_offset:#x} bytes into the table {split_table} of overlay 4's data ({edited}): the "
         "error that a label splits a table", {"add": (label, label_addr, split_table)}, split),
        (f"{gap_label} added into the table {GAP_CONTROL} of overlay 4's data, just after an empty entry ({edited}): "
         f"the error that nothing reaches the function addresses after it, and files of those functions cut off",
         {"add": (gap_label, gap_addr, GAP_CONTROL)}, gap),
        (f"{pc_only}, a PC-only name, declared in include/port_decls.h alone and used in {control_file}: the same "
         "list as the decompilation itself, without an error", {"pc_only": True}, same_list),
        (f"the same, with the tool's reading of include/port_decls.h left out ({SKIP_PORT_DECLS}): an error at the "
         f"use of {pc_only} in {control_file}, and none but at the decompilation's own PC-only names",
         {"pc_only": True, "args": [SKIP_PORT_DECLS]}, pc_only_unread),
        (f"a call of {OUTSIDE_CONTROL}, a function of overlay 1, added to {control_file}: an error at that call, "
         "because the program does not have overlay 1", {"use": OUTSIDE_CONTROL}, outside(OUTSIDE_CONTROL)),
        (f"a call of {OUTSIDE_ADDRESS_CONTROL}, another name of overlay 1's {at_other[0]}, added to {control_file}: "
         "an error at that call, because overlay 4 has no function at that address",
         {"use": OUTSIDE_ADDRESS_CONTROL}, outside(OUTSIDE_ADDRESS_CONTROL)),
        (f"a new label D_{row_addr:08X} started inside {row_label}, a label of the overlay table ({row_file}): the "
         "error that an overlay's address lies in a label that OVERLAY_TABLE_LABELS does not name",
         {"split_asm": (row_file, row_label, row_addr)}, only_error(row_error)),
        (f"{foreign_data}, a data name of overlay 1 inside overlay 4's code, used in {foreign_file}: an error at that "
         "use, because files of other overlays use the name", {"use_in": (foreign_file, foreign_data, False)},
         outside(foreign_data, foreign_file, "overlay 1")),
        (f"a call of {FOREIGN_FUNCTION_CONTROL}, another name of overlay 3's {foreign_fn[0]} at an address in overlay "
         f"4's data, added to {control_file}: an error at that call", {"use": FOREIGN_FUNCTION_CONTROL},
         outside(FOREIGN_FUNCTION_CONTROL, control_file, foreign_fn[0])),
        ("the first row of docs/sdk_functions.md's table without the backquotes around its name, the second with its "
         "library cut short and the third without its leading '|': an error at each of the three lines",
         {"sdk_rows": True}, sdk_rows),
        ("the last row of docs/sdk_functions.md's table that the choices do not name taken out: an error, because the "
         "table has one row fewer than SDK_TABLE_ROWS", {"sdk_drop": True}, sdk_count),
    ]
    boot = boot_controls(tree)
    if isinstance(boot, int):
        return boot
    boot_inputs, boot_base, boot_list = boot[0], boot[1], boot[2]
    controls += boot[3]
    inputs = sorted(d.files_read)
    script = str(Path(__file__).resolve())
    sdk_lines: list[int] = []       # the lines that break_sdk_rows() changes, set when the copy is made
    failed = 0
    with tempfile.TemporaryDirectory(prefix="port_filelist_selftest_") as tmp:
        print(f"port_filelist self-test: the {len(inputs)} files the tool reads in {tree}, copied for each control "
              f"into {tmp}")
        copies = [Path(tmp) / f"control{number}" for number in range(1, len(controls) + 1)]
        for copy, (title, change, check) in zip(copies, controls):
            for path in (boot_inputs if change.get("set") == "boot" else inputs):
                dest = copy / path.relative_to(tree)
                dest.parent.mkdir(parents=True, exist_ok=True)
                shutil.copyfile(path, dest)
            try:
                edit_symbols(copy, **{k: v for k, v in change.items() if k in ("remove", "add")})
                if change.get("pc_only"):
                    add_pc_only_name(copy)
                if change.get("use"):
                    add_use(copy, control_file, change["use"], call=True)
                if change.get("use_in"):
                    add_use(copy, *change["use_in"])
                if change.get("sdk_rows"):
                    sdk_lines[:] = break_sdk_rows(copy)
                if change.get("sdk_drop"):
                    drop_sdk_row(copy)
                if change.get("split_asm"):
                    split_asm_label(copy, *change["split_asm"])
                if change.get("use_call"):
                    add_use(copy, *change["use_call"], call=True)
                if change.get("row_word"):
                    change_word(copy, change["row_word"][0])
            except InputError as exc:
                print(f"self-test FAILED: cannot set up the control '{title}': {exc}")
                return 1
        # The tool on each copy, as a separate program, SELF_TEST_JOBS at a time.
        results: list[tuple[int, str, str]] = []
        for first in range(0, len(controls), SELF_TEST_JOBS):
            runs = [subprocess.Popen([sys.executable, "-B", "-I", script, "--decomp", str(copy), "--set",
                                      change.get("set", "match"), "--roots-only"] +
                                     change.get("args", []),
                                     cwd=copy, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
                    for copy, (title, change, check) in list(zip(copies, controls))[first:first + SELF_TEST_JOBS]]
            for run in runs:
                out, err = run.communicate()
                results.append((run.returncode, out, err))
        for copy, (title, change, check), (status, out, err) in zip(copies, controls, results):
            files = out.splitlines()
            errors = [e for e in err.splitlines() if e.startswith("error: ") or _LOCATED_ERROR.match(e)]
            problem = check(copy, status, files, errors, err)
            print(f"{'ok' if problem is None else 'FAILED':6}  {title}")
            print(f"        exit status {status}, {plural(len(files), 'file')} listed")
            if change.get("set") == "boot":     # the errors of the decompilation itself are not printed again
                own = [e for e in errors if e in boot_base]
                errors = [e for e in errors if e not in boot_base]
                print(f"        the {plural(len(own), 'error')} that the tool gives on the decompilation itself (of "
                      f"{len(boot_base)}), and {len(errors)} more:")
            print("".join(f"        {e}\n" for e in errors), end="")
            if problem is not None:
                failed += 1
                print(f"        not as expected: {problem}")
                if not errors:
                    print("".join(f"        | {e}\n" for e in err.splitlines()), end="")
    print(f"self-test {'passed' if not failed else 'FAILED'}: {len(controls) - failed} of {len(controls)} controls "
          "behaved as expected")
    return 1 if failed else 0


# =====================================================================================================================
# The command line
# =====================================================================================================================

def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0],
                                 epilog="Exit status: 0 the list is complete; 1 a name could not be found or data is "
                                        "reached by nothing, so the list may be short; 2 the inputs are missing or "
                                        "disagree, or a wrong command line. "
                                        "How the tool works: see the comment at the top of tools/port_filelist.py.")
    here = Path(__file__).resolve().parent.parent
    ap.add_argument("--decomp", type=Path, default=here, help="the decompilation's folder (default: %(default)s)")
    ap.add_argument("--set", choices=sorted(SETS), default="match", help="which program's files (default: match)")
    ap.add_argument("--output", type=Path, metavar="FILE",
                    help="write the list to FILE (only when its text changes) instead of standard output")
    ap.add_argument("--depends", type=Path, metavar="FILE",
                    help="write the files the list depends on to FILE, one absolute path per line (for CMake's "
                         "CMAKE_CONFIGURE_DEPENDS)")
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--explain", metavar="FILE", help="print how the walk reached FILE (a src/... path)")
    mode.add_argument("--surface", action="store_true",
                      help="print the replaced code the listed files use, the main program's uses of overlay "
                           "functions, the data tables followed and the other names, instead of the list")
    mode.add_argument("--self-test", action="store_true",
                      help="run the negative controls on copies of the inputs in a temporary folder")
    ap.add_argument("--root", action="append", default=[], metavar="FUNCTION",
                    help="experiment: start the walk from FUNCTION instead of the set's roots (repeatable)")
    ap.add_argument("--roots-only", action="store_true",
                    help="list only what the roots reach: leave out the files that SET_WHOLE_OVERLAYS adds")
    ap.add_argument("--redirect", action="append", default=[], metavar="OLD=NEW",
                    help="experiment: read every use of the name OLD as NEW (repeatable)")
    # for a control of --self-test only: the names declared only in include/port_decls.h are then not found
    ap.add_argument(SKIP_PORT_DECLS, action="store_true", help=argparse.SUPPRESS)
    # for the controls of --self-test only: FILE=1,4 gives a file of the main program that view instead of MAIN_VIEWS's,
    # FILE= takes it out of MAIN_VIEWS
    ap.add_argument(MAIN_VIEW_OPTION, action="append", default=[], help=argparse.SUPPRESS)
    # for a control of --self-test only: FILE:NAME takes that call out of OVERLAY_ENTRY_CALLS
    ap.add_argument(DROP_ENTRY_CALL_OPTION, action="append", default=[], help=argparse.SUPPRESS)
    a = ap.parse_args()
    root = a.decomp.resolve()
    if a.self_test:
        if a.root or a.redirect or a.output or a.depends or a.skip_port_decls or a.main_view or a.drop_entry_call:
            ap.error(f"--self-test takes no --root, --redirect, --output, --depends, {SKIP_PORT_DECLS} or "
                     f"{MAIN_VIEW_OPTION} or {DROP_ENTRY_CALL_OPTION}")
        return self_test(root)
    if a.explain and (a.output or a.depends):
        ap.error("--explain takes no --output or --depends")
    if any("=" not in x for x in a.redirect):
        ap.error("--redirect takes OLD=NEW")
    if any(not re.fullmatch(r"[^=]+=(\d+(,\d+)*)?", x) for x in a.main_view):
        ap.error(f"{MAIN_VIEW_OPTION} takes FILE=OVERLAYS (numbers separated by commas, or none)")
    views = {x.split("=")[0]: tuple(int(v) for v in x.split("=")[1].split(",")) if x.split("=")[1] else None
             for x in a.main_view}
    for option, path in (("--output", a.output), ("--depends", a.depends)):
        if path is not None and (path.resolve() == root or root in path.resolve().parents):
            ap.error(f"{option} {path}: the file must lie outside the decompilation {root}")

    roots = a.root or list(SETS[a.set])
    set_name = "custom (--root, --redirect)" if a.root or a.redirect else a.set
    try:
        d, res = find_files(root, roots, dict(x.split("=", 1) for x in a.redirect), not a.skip_port_decls,
                            tuple(SET_OVERLAYS.get(a.set, ())),
                            () if a.root or a.redirect or a.roots_only
                            else tuple(SET_WHOLE_OVERLAYS.get(a.set, ())), views,
                            [tuple(x.split(":", 1)) for x in a.drop_entry_call],
                            () if a.root or a.redirect else STAND_INS.get(a.set, ()))
        # for another set than "match": the files beyond the match's list (not for an experiment)
        beyond = None
        if a.set != "match" and not (a.root or a.redirect or a.explain or a.roots_only):
            md = Decomp(root, tuple(SET_OVERLAYS["match"]))
            md.read_c(not a.skip_port_decls)
            match = walk(md, list(SETS["match"]), {}, tuple(SET_WHOLE_OVERLAYS["match"])).files
            beyond = sorted(set(res.files) - set(match))
    except InputError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    status, errors = problems(d, res)
    if a.explain:
        for line in errors:
            print(line, file=sys.stderr)
        reached = explain(d, res, a.explain)
        return status or (0 if reached else 1)

    for line in errors + summary(d, res, set_name, roots, beyond):
        print(line, file=sys.stderr)
    text = "".join(f + "\n" for f in res.files)
    if a.surface:
        sys.stdout.write(surface(d, res))
    elif not a.output:
        sys.stdout.write(text)
    if status == 0:
        if a.output:
            write_if_changed(a.output, text)
        if a.depends:
            write_if_changed(a.depends, "".join(f"{p.as_posix()}\n" for p in depends(d)))
    elif a.output or a.depends:
        print("port_filelist: --output and --depends not written, because the list is not complete", file=sys.stderr)
    return status


def stop(signum, frame) -> None:
    """Stopped from outside (kill, a timeout): leave the way Ctrl-C does, so that --self-test's temporary folder is
    still deleted."""
    raise KeyboardInterrupt


def run_main() -> int:
    """main(), with a fault in this tool turned into exit status 2, so that a build system or a check never takes it
    for the 1 of a name that could not be found."""
    signal.signal(signal.SIGTERM, stop)
    try:
        return main()
    except KeyboardInterrupt:
        print("port_filelist: stopped before it finished", file=sys.stderr)
    except Exception:
        traceback.print_exc()
        print("port_filelist: error: the error above is a fault in tools/port_filelist.py itself, or an input it "
              "cannot read", file=sys.stderr)
    return 2


if __name__ == "__main__":
    sys.exit(run_main())
