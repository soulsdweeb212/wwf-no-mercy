# The PC port and TARGET_PC

The PC port, [Final Mutiny](https://github.com/soulsdweeb212/final-mutiny) (a separate repository built on
LibUltraShip, "LUS"), compiles the game's C straight from this tree's `src/`. It keeps no copy of it. This page explains
how one set of files builds both the matching N64 ROM and the PC program, and what the PC side of this tree holds.

The PC edits live on this repository's branch `port-groundwork`. The branch `main` holds the matching decompilation
alone: a name or a comment found while porting goes to `main` first and reaches `port-groundwork` by a merge, and PC
code is never committed to `main`.

## TARGET_PC

- The PC build defines the preprocessor symbol `TARGET_PC` when it compiles game files. `build.py`, the N64 build,
  never defines it.
- Where the PC needs different code, the file gets an `#ifdef TARGET_PC` block with the PC version, and the N64 code
  stays as it was in the `#else` branch. Every block starts with a comment that says why the PC differs.
- Where a whole function differs, the block holds a second definition of the function; the N64 definition follows in
  the `#else` branch, unchanged.
- Test `TARGET_PC`, never `__GNUC__`: the N64's compiler, KMC GCC 2.7.2, defines `__GNUC__` too.
- KMC GCC has no `_Static_assert`, and `long` is 8 bytes on 64-bit Linux but 4 on 64-bit Windows: the game's C uses
  `s32` and the other sized types of `common.h`.

## The N64 build does not change

Without `TARGET_PC`, `port.h` is one typedef and macros that stand for the original code, and every `TARGET_PC` block
is skipped, so the N64 compiler produces the same code as before. Two checks prove it for the whole game; run both in
this folder after every change for the port:

```
python3 build.py                 # must end with "identical": the built ROM equals your copy byte for byte
python3 tools/check_rodata.py    # must report 0 not found: the jump tables and constants of the C match the ROM
```

`tools/port_check.py` (below) proves it for one file at a time, without `build.py`.

## What port.h provides

[`include/port.h`](../include/port.h) is included at the end of `common.h`, so every game file sees it. These have an
N64 and a PC form:

| Name | On N64 | On PC | Why |
| :-- | :-- | :-- | :-- |
| `uptr` | `u32` | `uintptr_t` | An integer as wide as a pointer, for arithmetic on addresses. A `u32` would cut a 64-bit address in half. |
| `READ_BE16/32/64(p)` | `*(u16 *)(p)` and so on | reads the bytes one at a time, big-endian | ROM data is big-endian like the N64; a PC is little-endian. |
| `PTR_TO_SLOT(p)`, `SLOT_TO_PTR(s)` | the argument itself | a 32-bit handle from the port's handle table, and back | For a pointer kept in a 4-byte field of a record whose layout other code depends on. Not used yet. |

These exist only under `TARGET_PC`:

- `WRITE_BE16/32(p, v)`: store a value in the N64's byte order, into data that stays big-endian on the PC (textures
  and palettes, which LUS reads that way).
- `port_fatal(fmt, ...)`: print a message and stop the program. The port implements it.
- The ROM loader's PC interface (see [The ROM loader on the PC](#the-rom-loader-on-the-pc)): `RomAddr`, `ResDesc`,
  the ROM addresses `ROM_RES_BASE`, `ROM_RES_TABLE` and `ROM_RES_TABLE_SZ`, `RES_COUNT`, and the port functions the
  loader calls, `port_rom_read`, `port_res_loaded`, `port_heap_alloc` and `port_heap_free`.
- A check that the PC is little-endian, as the PC code assumes.
- **Renames** of the game's functions that have the name of a C library function. A rename changes the calls, the
  declarations and the game's own definition alike, so the game never defines a function under a name that the C
  library or LUS also has, and a game call never reaches the library's version by mistake:
  - `sqrtf` becomes `n64_sqrtf` (libultra's, one `sqrt.s`; LUS's renderer calls the C library's `sqrtf`);
  - `bcopy` and `bzero` become `port_bcopy` and `port_bzero`;
  - `strchr`, `ldiv` and `lldiv`, which libultra's `printf` code (`_Printf`, `_Ldtob`, `_Litob`) calls, become
    `n64_strchr`, `n64_ldiv` and `n64_lldiv`;
  - `__udivdi3` and `__umoddi3` (the N64 compiler's runtime for 64-bit unsigned division) become `port_udivdi3` and
    `port_umoddi3`.

The renames apply only to text that comes after `port.h`, which `common.h` includes last. So a game file that needs a
system header includes it before `common.h`; otherwise the renames would also rename the header's declarations.
`src/main/sqrtf.c` does not include `common.h` (it declares `sqrtf` static), so it renames itself.

Not here yet: the display-list command `Gfx` and `DL_ADDR` (an address written into a display list). Every game file
that builds display lists still defines its own `Gfx`; they come with the port's first display lists.

## The PC declarations: port_decls.h

Game files declare what they call themselves, and many declare the same function with other types: an int where the
function takes a pointer, an old-style `()` declaration. On the N64 that works, and the matched code depends on those
exact declarations. On a 64-bit PC such a call can go wrong: a pointer is 8 bytes there, and floats travel in
registers of their own. [`include/port_decls.h`](../include/port_decls.h) gives the PC one declaration per function or
variable, with the types of its definition, and the game files keep their own declarations for the N64 only
(`#ifndef TARGET_PC`). `common.h` includes it as its last line, on the PC only. It starts with `sqrtf`, which
`common.h` declares static for the N64, and declares the ROM loader's functions and variables.

So far only the files that have PC code keep their declarations for the N64 only. A game file that declares one of
these functions with other types still fails to compile for the PC, and gets the same treatment when the port first
compiles it.

## The ROM loader on the PC

The game's resources (19458 of them, 8250 compressed) are loaded by seven functions in `src/main`, which have PC code:

| Function | What it does | On the PC |
| :-- | :-- | :-- |
| `func_80003AB0` | Reads the resource table from ROM and works out each resource's size | ROM addresses as numbers; the table's words read big-endian |
| `func_80003BD0` | Looks a resource up: where it is in ROM, its size, whether it is compressed | writes a 16-byte `ResDesc`; a bad id stops with a message, where the N64 hangs |
| `func_80003C94` | Loads a resource, unpacking it if it is compressed | the destination is a pointer, not an `s32`; it calls `port_res_loaded` after each load |
| `func_80003D64` | The LZSS unpacker | reads the unpacked size big-endian (one line) |
| `func_8000062C` | Reads ROM by PI DMA | `port_rom_read` copies from the ROM the port has checked |
| `func_800007D4`, `func_8000093C` | Allocate and free heap blocks | the port's heap, `port_heap_alloc` and `port_heap_free` |

On the N64 a ROM address is a linker symbol such as `D_1BD150`; the PC build does not link those, so `port.h` gives
the PC code the same addresses as numbers. The heap cannot run on a 64-bit PC as it is: its block header grows from 16
bytes to 24, while `func_800007D4` counts the heap and each request in 16-byte units. `D_800A945C`, the count of blocks
in use, is kept on the PC too.

The port's `rom_loader` test loads every resource with these functions and compares them with a second reader of the
ROM, written separately in Python (the port's `docs/GAME_CODE.md`).

## The hand-written routines on the PC

40 functions of `src/main` keep the ROM's own instructions in a top-level `asm()` block: the original was written in
assembly. Each file also holds a C version under `#ifdef NON_MATCHING`, tested against the ROM's instructions in a MIPS
interpreter. The PC build defines `NON_MATCHING`, so it compiles the C version, unless the file has a PC version of its
own:

- **From their C version:** the six matrix routines of libultra's gu library (`func_80038820` guMtxIdentF,
  `func_80038880` guMtxF2L, `func_80038900` guMtxCatF, `func_80038A00` guScaleF, `func_80038A60` guNormalize,
  `func_80038AC0` guTranslateF), `func_8003FFC0` (64-bit signed division, which `lldiv` calls) and `func_80040280`
  (64-bit integer to float). The last one truncates where a PC's conversion rounds, so the game must call it, not cast.
- **With a PC version:** `bcopy`, `bzero` and `func_80036600` (bcmp). Their C versions only work on the N64: they
  treat addresses as 32-bit numbers, `bcopy`'s holds a MIPS instruction, and `bcmp`'s reads words in the N64's
  byte order. The PC versions give the same results with the compiler's `memmove`, `memset` and `memcmp`.
- **Not compiled for the PC:** the rest drive the N64's CPU itself (interrupts, the timer, the caches, the TLB, the
  exception handler and the switching of threads) or are runtime routines for 64-bit numbers, which the N64
  compiler's own code calls (a PC does those sums itself). The PC has no such hardware, and the port gives their
  callers stand-ins.

## Checking one file: tools/port_check.py

The port compiles the game's own C from this tree, so a change for the PC must leave the N64 build exactly as it was
and must also compile on a 64-bit PC. `tools/port_check.py` proves that one file at a time, so several people can work
on different files at once without running `build.py`:

```
python3 tools/port_check.py src/main/bcopy.c     # the files given
python3 tools/port_check.py --changed            # every file under src/ or include/ changed since the last commit
```

Every file gets four checks against git's last commit (HEAD):

1. **N64 view.** The text the N64 compiler reads, with every `TARGET_PC` block taken out, must be the same as HEAD's.
2. **N64 object.** KMC GCC compiles the file and HEAD's version as `build.py` does; both objects must hold the same
   code, relocations, data and symbols.
3. **PC compile.** gcc and clang compile the file with the port's flags (`PC_FLAGS` in the tool): no errors, and no
   warning that HEAD's version does not also have.
4. **No asm.** No `asm` is left in the text the PC compiles: an x86 assembler accepts some MIPS instructions as other
   instructions, so a compile alone cannot catch it.

Check 1 fails for a new file, which has nothing at HEAD to compare with, and for a header whose N64 text changes on
purpose (as `common.h`'s did when it began to include `port.h`): only `build.py` can prove those.
