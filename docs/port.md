# The PC port and TARGET_PC

The PC port, [Final Mutiny](https://github.com/soulsdweeb212/final-mutiny) (a separate repository built on
LibUltraShip, "LUS"), compiles the game's C straight from this tree's `src/`. It keeps no copy of it. This page explains
how one set of files builds both the matching N64 ROM and the PC program, and what the PC side of this tree holds.

The PC edits live on this repository's branch `port-groundwork`. The branch wwf-no-mercy `main` holds the matching
decompilation alone: a name or a comment found while porting goes to wwf-no-mercy `main` first and reaches
`port-groundwork` by a merge, and PC code is never committed to wwf-no-mercy `main`.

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
| `PTR_TO_SLOT(p)`, `SLOT_TO_PTR(s)` | the argument itself | a 32-bit handle from the port's handle table, and back | For a pointer kept in a 4-byte field of a record whose layout other code depends on. |
| `SLOT_OF(T)`, `SLOT_PTR(T, s)`, `PTR_SLOT(p)` | `T *`, `s`, `p` | `u32`, the address behind a handle, a handle | The same handles in lines that both builds read (below). |

**Handles in shared lines.** Some records keep their N64 layout on the PC, with a 4-byte handle in each field that holds
an address, because hundreds of files read them by the N64's offsets. Their fields are used in so many places that PC
blocks would repeat most functions. So these three macros stand in lines that both builds read:

```c
typedef struct Task { u8 pad0[0x2C]; SLOT_OF(Man) man; } Task;   /* N64: Man *man;             */
hp = SLOT_PTR(Man, task->man)->hp;                               /* N64: hp = task->man->hp;   */
task->man = PTR_SLOT(other);                                     /* N64: task->man = other;    */
```

On the N64 each stands for exactly the original text. `tools/port_check.py` proves it: it puts that text back, and the
line must then have the same C tokens as HEAD's. On the PC the field is a `u32`: following it without `SLOT_PTR` does
not compile. Arithmetic on it, a comparison with another number and a call of a function without a prototype do
compile, and would use the handle's number. `SLOT_PTR(void, x)` also serves where the N64 code passes an `s32` field
that holds an address. This is the only exception to the rule that PC code stands in `TARGET_PC` blocks.

These exist only under `TARGET_PC`:

- `WRITE_BE16/32(p, v)`: store a value in the N64's byte order, into data that stays big-endian on the PC (textures
  and palettes, which LUS reads that way).
- `port_fatal(fmt, ...)`: print a message and stop the program. The port implements it.
- The ROM loader's PC interface (see [The ROM loader on the PC](#the-rom-loader-on-the-pc)): `RomAddr`, `ResDesc`,
  the ROM addresses `ROM_RES_BASE`, `ROM_RES_TABLE` and `ROM_RES_TABLE_SZ`, `RES_COUNT`, and the port functions the
  loader calls, `port_rom_read`, `port_res_loaded`, `port_heap_alloc` and `port_heap_free`.
- The overlays' PC interface: `port_overlay_load(row)`, which `func_8000073C` calls to give an overlay's variables
  their starting values, and `port_loaded_overlay(slot)`, which says which overlay is in a slot (`PORT_SLOT_1` at
  0x800D9960: overlay 1 or 4; `PORT_SLOT_2` at 0x80106760: overlay 2, 3 or 5, or 0 while overlay 4 fills both). Game
  code that calls an address where several overlays have a function asks it and calls that overlay's function by
  name. The port implements both.
- A check that the PC is little-endian, as the PC code assumes.
- **Renames** of the game's functions that have the name of a C library function. A rename changes the calls, the
  declarations and the game's own definition alike, so the game never defines a function under a name that the C
  library or LUS also has, and a game call never reaches the library's version by mistake:
  - `sqrtf` becomes `n64_sqrtf` (libultra's, one `sqrt.s`; LUS's renderer calls the C library's `sqrtf`);
  - `bcopy` and `bzero` become `port_bcopy` and `port_bzero`;
  - `strchr`, `ldiv` and `lldiv`, which libultra's `printf` code (`_Printf`, `_Ldtob`, `_Litob`) calls, become
    `n64_strchr`, `n64_ldiv` and `n64_lldiv`;
  - `__udivdi3` and `__umoddi3` (the N64 compiler's runtime for 64-bit unsigned division) become `port_udivdi3` and
    `port_umoddi3`;
  - `osCartRomInit` and `osInvalDCache` (libultra's own names) become `port_osCartRomInit` and `port_osInvalDCache`,
    because LibUltraShip defines functions of the same names. The port supplies its versions.

The renames apply only to text that comes after `port.h`, which `common.h` includes last. So a game file that needs a
system header includes it before `common.h`; otherwise the renames would also rename the header's declarations.
`src/main/sqrtf.c` does not include `common.h` (it declares `sqrtf` static), so it renames itself.

Also only under `TARGET_PC`, for display lists and the records that hold addresses:

- `Gfx`: one display-list command. On the N64 it is two 32-bit words (8 bytes), and each game file that builds display
  lists defines its own type for it. On the PC it is two pointer-wide words (16 bytes), laid out like LibUltraShip's,
  so that a list the game builds can go to LibUltraShip's renderer as it is. A game file that defines its own command
  type keeps it behind `#ifndef TARGET_PC` once it compiles for the PC, and uses this `Gfx` there.
- `DL_ADDR(p)`: the address of display-list data (another list, vertices, a texture, a palette) as a command word holds
  it. The N64 code writes the physical address; the PC writes the pointer itself, which must be even (an odd one stops
  the program, because the renderer would read it as a segment address).
- The PC layouts of the records that hold real addresses. An address field is 4 bytes on the N64 and 8 on the PC, so
  every field after the first address moves:
  - `ModelPart`: a model part's display record (0x34 bytes on the N64, 0x58 on the PC).
  - `ModelPool`: a pool of vertices and commands (0x10 and 0x20).
  - `SpritePair`: an effect sprite's texture and palette (8 and 0x10).
  - `SceneNode`: a transform in a scene's tree, with the vertices and the display list it draws (0xDC and 0xF8).
  - `WorkBlock`: what is drawn for a node, with its two matrices (0xB8 and 0xD0).
  - `FrameRecord`: a frame buffer and the perspective's scale (8 and 0x10).
  - `GfxBuffer`: the commands of one display list, with the `GfxTask` that sends it (0x2F58 and 0x5E68).

  A game file uses these types on the PC, or a view of its own that follows them. An array of such records is declared
  in `port_decls.h`, and a file steps through it by the type: no number stands for an offset or a row size.

**Names inside other objects.** The N64 code often gives a place inside an array or a record a name of its own:
`D_8015967C` is the third number of the vector `D_80159674`, and `D_8016AE24` the field at +0x14 of the records at
`D_8016AE10`. Some names even stand for an address before a table, which the code only reaches with the table's
smallest index (`D_801667C0` is 100 rows before `D_8016AE10`, whose numbers start at 100). On the PC two names are two
variables, and the compiler assumes that a write through one does not change the other, so placing both in the same
memory would not help: it could still use an old value. So the PC text makes such a name a macro that reaches the
place through the object, and only the object is a variable:

```c
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. ... */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
```

Two names are an exception to the rule that a name `D_XXXXXXXX` stands for its address: on the PC `D_80143CE6` and
`D_80143D32` are the tables that the N64 code reaches through them, 38 `u16` each at 0x80144670 and 0x801446BC.

The port defines each object as one C variable of its whole size. One block of memory with the game's names placed in it
at their N64 distances would not do, because the compiler also expects an array of 16 bytes or more to lie on a 16-byte
boundary, and may clear or copy it with instructions that stop the program elsewhere.

## The PC declarations: port_decls.h

Game files declare what they call themselves, and many declare the same function with other types: an int where the
function takes a pointer, an old-style `()` declaration. On the N64 that works, and the matched code depends on those
exact declarations. On a 64-bit PC such a call can go wrong: a pointer is 8 bytes there, and floats travel in
registers of their own. [`include/port_decls.h`](../include/port_decls.h) gives the PC one declaration per function or
variable, with the types of its definition, and the game files keep their own declarations for the N64 only
(`#ifndef TARGET_PC`). `common.h` includes it as its last line, on the PC only. It starts with `sqrtf`, which
`common.h` declares static for the N64, and declares the ROM loader's functions and variables, those of the model,
sprite and picture builders that have PC code, and the arrays of records that hold addresses.

Before step 16 the header declared 257 functions and 154 variables, in these groups:

- `sqrtf`, the ROM loader, the model parts and their pools, the effect sprites and the pictures: 25 functions and 9
  variables, the code that has PC code of its own, and the functions that code calls (the sections below).
- 120 variables that hold addresses in records or arrays: the arrays of `port.h`'s `SceneNode`, `ModelPart`,
  `ModelPool`, `SpritePair` and `FrameRecord`, each with as many rows as the N64's memory has room for; display lists
  and the pointers to them; and arrays of records whose types the header itself defines (`TextSprite`, `MeshPart`,
  `TexPart`, `MeshRing`, `AnimChannel` and `EffectLists`).
- The callees of the calls that `tools/port_calls.py` rates crash or wrong value: 180 functions, each with the types
  of its definition as the PC compiles it. 83 are game functions of the main program, 90 of overlay 4, and 7 are SDK
  functions that the port replaces. Where the definition's file declares an SDK record without a tag, the parameter
  is `void *`, so two of those definition files, `src/main/func_80000D38.c` and `src/main/func_80036E00.c`, do not
  compile against the header; the PC compiles none of the 7.
- 16 forward-declared struct tags (`struct Man`, `struct Obj`, `struct C` and others), for the parameters that point
  to a struct which the definition's file defines under that tag. A tag names one type in each file. A caller whose
  file defines its own struct under the same tag, with another layout, passes it without a message; short tags such
  as `C`, `E` and `W` are defined in 10, 39 and 21 of the developer program's files.
- 42 more such callees, in a block of their own. Most take a record whose type only the definition's file has. The
  parameter is then `void *`, or a pointer to a tag with the function's address in it (`struct Place_80012130`), so a
  caller's own record type never passes for it without a message. Six others, `func_800015B4`, `func_8000C548`,
  `func_8000E4BC`, `func_8000E6C0`, `func_80010FC4` and `func_800DB420`, take `s32` on the N64 where their callers
  declare and pass a float. There a float that follows an integer or pointer argument travels as an integer would, in
  an integer register or, from the fifth argument on, in a stack slot, so the function receives the float's bits. Their
  PC definitions take the floats. (An `s32` declaration would make the PC convert each float's value; no compiler says
  so, but `tools/port_calls.py` does, as class C1.)
- 24 variables that game files declare both as a pointer and as an integer. Each is declared once, with a pointer type
  that keeps every file's arithmetic on it as it was (for example a byte pointer where a file adds byte offsets),
  except `D_8014D1D8`, which every file passes to an `s32` parameter: it is `s32[]`.
- 10 functions of the main program and the pointer `D_80047E90`: five whose PC definitions take the registers that
  their N64 versions pass on, the four functions they call (`func_8000AE78`, `func_8000B4B8`, `func_8000B560`,
  `func_8000A690`), and `func_8000BAD8`, which calls them. On the N64, `func_8000B530` and `func_8000B5E8` return
  nothing and leave an address in `v0`, and `func_8000B5E8`, `func_8000AAF4`, `func_8000AA80` and `func_8000AB64`
  take fewer parameters than they pass on: their caller's `a0` (and `a1`) reach the next call unchanged. Their PC
  definitions take those parameters, and those of `func_8000B530` and `func_8000B5E8` return that address.
- For the natural boot (step 16), a section for overlay 1, the front end that the opening, the menus and
  create-a-wrestler share: `MenuKey`, the key that overlay 1 is asked to draw by (a resource id, the address of a
  text, or a number to draw as digits, which the N64 keeps in one 32-bit word and tells apart by its sign; on the PC
  it is as wide as a pointer, and `menu_key_is_text`, `menu_key_number` and `menu_key_text` replace the sign tests
  and tags), adapted from Turnbuckle Dive's menu keys; `MenuCacheEntry`, the entries of overlay 1's cache
  `D_80104D30`; `MenuPicture`, the 16-byte header of its "TEX" pictures, whose numbers the port turns into the PC's
  byte order when the picture is loaded; and the PC types of the nine functions of overlay 1 that the other overlays
  call (`func_800DF3BC_ovl1`, which finds a cached text or resource, and the picture and text functions around it).
  Sections for the other parts of the boot follow it, named by what their code does.

Game files that declare one of these names with other types keep their own declaration for the N64 only. 769 files
of the developer program's set (`tools/port_filelist.py --set match`) hold 1,671 such guards; the files
with PC code of their own use `#ifdef TARGET_PC` blocks and guards of the same kind. Each guard holds only
declarations, starts with a comment that names what the PC declares instead, and ends with `#endif`. From
`src/main/func_8000B4B8.c`:

```c
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4, func_80003BD0 and func_80003C94 */
void func_80003BD0(s32 *, s32);
s32 func_800007D4(s32);
void func_80003C94(s32 *, s32, s32);
#endif
```

Where one line declares several names and only some of them have a declaration in the header, the guard has an
`#else` branch that declares the others again, with their N64 types. A local `typedef ... Gfx` stands behind the same
kind of guard, because `port.h` defines `Gfx` on the PC.

`D_800A945C` is deliberately not in the header. The heap counts its blocks in the `s32` there, and other files read and
write single bytes behind it (+0x6 to +0x14) under the same name, as a record or as bytes. Each of those views is right
for its file, and none holds a pointer. The port's definition must cover all the bytes.

The other game files, which the developer program does not compile, keep their declarations as they are. A file that
declares one of these names with other types fails to compile for the PC, and gets the same treatment when the port
first compiles it.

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

### The resources' byte order

Resources are big-endian, like everything in the ROM. The game's files read them in one of three ways:

- **Byte by byte**, or through bit fields put together from bytes: the packed costumes, moves and looks, the animations'
  poses (`func_800135D0`) and their 0x24-byte rows, the fonts. They need nothing.
- **Big-endian on the PC too**: meshes, textures and palettes. LibUltraShip's renderer reads textures and palettes
  that way, so the files that look at their 16-bit values use `READ_BE16`, and those that change them `WRITE_BE16`:
  `func_8000C1A8` (a mesh's 16-bit texture coordinates), `func_8000C674`, `func_80010800`, `func_80019550`,
  `func_800196F0`, `func_800DC52C` and `func_800DC5A8` (palettes), `func_800E1540` (a texture's header).
  `func_800119A4` reads the animations' first four bytes straight from the ROM, also with `READ_BE16`.
- **As plain integers**: five resources, whose numbers the port turns into the PC's order once, when
  `func_80003C94` reports them to `port_res_loaded`. Files that read them have no PC code for it.

| Resource | Numbers that the port turns | Read by |
| :-- | :-- | :-- |
| 0x2 | 0x200 16-bit offsets at its start; strings follow | `func_8000AFD4`, `func_8000B004`, `func_8000B780` |
| 0x1EE, 0x1EF | in each 0x24-byte row: 16-bit at +0, +2, +4 and +0x1C, 32-bit at +0x20 | the copies and rows at `D_800AA050`, `D_800A5FB8` and a man's +0x320 |
| 0x1F0, 0x1F1 | all, 16-bit | `func_80130878` and six more; `func_8013CBAC` |

So a file that reads one of those five uses the field's whole width, as the N64 does: a single byte of a 16-bit field,
or two fields as one word, would be wrong on the PC. The port's `src/res_convert.c` lists the ids of every kind, and
its `res_convert` test runs these functions beside the ROM's own instructions.

### The save's byte order

The port keeps the flash chip in a file, which must hold the N64's bytes, so that an emulator's save (Project64's
`.fla`, whose 32-bit words have their bytes reversed) loads and exports, and so that the PC's chip can be compared
byte for byte with the original's after the same presses. So the save image (`D_800F6134`, 0x7170 bytes, overlay 1)
holds the N64's bytes, and so do the pages on the chip:

- **Most of the image needs nothing**: it is a bit stream (`func_800082A8` writes it and `func_80008350` reads it,
  byte by byte), 7-bit texts, single bytes, or the wrestlers' 216-byte records, which are bit streams too. The items at
  +0x7018 keep their 16-bit number low byte first, by bytes, on both machines.
- **Its whole numbers are written big-endian on the PC**: the word at +0x6B84 (`func_800E4540_ovl1`, read by
  `func_800E451C_ovl1`), the 16-bit numbers of the run's block at +0x6D5C (`func_800ECFFC_ovl1`, read by
  `func_800ECEF0_ovl1`, `func_800ECE78_ovl1` and overlay 5's `func_801362BC_ovl5` and `func_80136508_ovl5`), and the
  codes of the run's rows of matches, which the N64 copies into the block whole (`save_put_run_rows` and
  `save_get_run_rows`, port_decls.h).
- **The pages are turned at the chip** (`flash_page_to_n64` and `flash_page_from_n64`, port_decls.h): the game keeps
  its three page buffers in the PC's order; `func_80004054` sends the chip a copy with the link, the number and, for a
  header page, the save counter, magic number, pages and count of chunks big-endian, and works the checksum out over
  those bytes; `func_80004148` checks a page as the chip gives it and then turns it back. A chunk's 0x78 bytes are the
  image's and are not turned.

The port's `save_order` test checks these bytes against values worked out from the assembly.

## The hand-written routines on the PC

Some of the main program's code is Nintendo's SDK (libultra, the audio libraries) or the N64 compiler's runtime:
[`docs/sdk_functions.md`](sdk_functions.md) lists every such function, with its library and how it was identified.
The port replaces most of it with its own code or LUS's, and keeps the few parts named below and in
`tools/port_filelist.py`.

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

## The developer program's files: tools/port_filelist.py

The port's developer program starts a match straight from the boot. It has the main program (`src/main`, the code
that is always in memory on the N64) and overlay 4 (`src/ovl4`, the match), and compiles only part of them: the files
that its start-up reaches, and the files that those reach in turn. [`tools/port_filelist.py`](../tools/port_filelist.py)
works out that list from the decompilation's own files. Run it in this folder:

```
python3 tools/port_filelist.py --set match                  # the list: one path per line, sorted (src/main/bcopy.c ...)
python3 tools/port_filelist.py --explain src/main/bcopy.c   # how the list reached one file
python3 tools/port_filelist.py --surface                    # what the listed files use outside the list
python3 tools/port_filelist.py --self-test                  # the negative controls described below
```

The list goes to standard output. A summary goes to standard error: how many files come from the main program's game
code, from the SDK code the port keeps and from overlay 4; which tables of function addresses the walk followed and how
many functions each holds; how many words of data hold a function's address, how many of them the walk followed, and
which of the rest nothing reaches (an error); how often the main program uses a function of an overlay by name; and
how many replaced files the listed files call into. The tool needs a decompilation that has been set up: the first
run of `build.py` extracts `asm/data/` and `assets/` from the ROM, and every run writes `build/game.ld` (without
`build/game.ld` the tool goes by `build.json` alone). It only reads the decompilation.

`tools/port_check.py --set match` compiles every file of this list for the PC (its checks 3 and 4).

### How it works

1. **It reads the C as the port compiles it.** The tool reads every C file named in `build.json` with `TARGET_PC`,
   `NON_MATCHING`, `AVOID_UB` and `F3DEX_GBI_2` defined, the settings of the port's compiler, so it follows the PC side
   of every `#ifdef TARGET_PC` and expands the macros of `include/`. For each function it notes the names that the
   function uses but does not declare itself: the functions it calls or takes the address of, and the variables it
   reads or writes.
2. **It finds what each name is.** A name can be a function of a C file (a `static` one counts only in its own file),
   another name of a function that `build.json` keeps as a symbol at the function's address (`D_800DEDE0` is
   `func_800DEDE0`), a variable (a `build.json` symbol, a label in `asm/data/`, or a C definition), a function the port
   supplies, declared in `port.h`, or a name that only the PC has, declared in `port_decls.h`. The tool reads those two
   headers on their own, with `common.h`'s typedefs, because it keeps no other declaration of a header. A name
   `D_XXXXXXXX` whose address lies in the main program's data is read by its address, even when it is no symbol and
   no label: PC code may name a place inside a labelled block that way. (So removing such a symbol from `build.json`
   is not noticed; the list stays the same, because the data is followed from the address.) A name that is none of
   these is an error: the tool names the file and line that use it, still prints the list it found, and exits with 1,
   because the name could be a function that the list is missing.
3. **It reads a name as its file sees memory.** The five overlays are loaded at two addresses and share them: at one
   address overlay 4 has a function, overlay 1 another function or its data, and overlay 2 its BSS (the variables that
   start as zero). The names do not always tell them apart: overlay 4's functions have plain names (`func_800EE640`;
   overlay 1's function at the same address is `func_800EE640_ovl1`), and data names (`D_...`) carry no overlay's
   mark at all. So the tool takes where each overlay lies from `build.json`'s segments, and reads every name as the
   file that uses it sees memory. A file of the main program sees the overlays that the set's program has, which is
   overlay 4 for the match. A file of an overlay sees its own overlay. Overlay 4's names spell out their address, so
   in a program without overlay 4 such a name stands for the function that an overlay of that program has there
   (`func_800D9960` would be overlay 1's entry `func_800D9960_ovl1` in a program with overlay 1); a name with an
   overlay's mark (`_ovl1`) names that overlay's function alone. A name that only an overlay outside the program
   can give a meaning is an error with the file and line: a function of overlay 1, 2, 3 or 5; a name `func_...` where
   such a function starts, also when overlay 4 has data there (`func_80144FE0`, overlay 3's function, lies in a table
   of overlay 4's data); or, in a file of the main program, an address inside overlay 4's code where no function
   starts (there another overlay has a function, its data or its BSS). In a file of overlay 4 such an address is
   overlay 4's own name, which `--surface` lists (`D_80143CE6` and `D_80143D32`: overlay 4 reaches a table of its
   data from an address below the table). It is an error when a function of another overlay starts there, or when
   files of another overlay use the name too: then it is their name for their data or BSS (`D_800F2954`, overlay 1's
   data).
4. **It follows function addresses in data.** Some functions are reached only through a table of their addresses:
   overlay 4 calls many of its functions through the tables `D_80144CF0` and `D_80145A10`. The tool reads the `.word`
   entries of the main program's data in `asm/data/`, and every 32-bit word of overlay 4's data
   (`assets/ovl4_data.bin`) that equals the address where a function of the main program or of overlay 4 starts. Each
   such word belongs to the label it lies in (an `asm/data/` label in the main program, a `build.json` symbol in overlay
   4's data), so a file that uses the label reaches every function in its table, also through other data that the data
   points at. A label inside a table would cut it in two, and the functions after the label would be lost, so two
   checks guard the tables. A run of function addresses that goes on past the next label stops the tool (exit 2). And
   every word of data that holds a function's address must be reached: by the walk, or from data that a replaced file
   uses (the 48 such words of the main program's data are libmus's tables, which only libmus uses). A word that
   nothing reaches is an error (exit 1): the second check also finds a label just after an empty entry of a table (a
   word that is 0; `D_80144CF0` has five), which the first cannot see. Files of the game that the walk does not reach
   do not count as a reason, because a cut-off part of a table can hold the address of a function that uses it. A
   word that only a replaced file's data reaches must hold the address of replaced code: if it names a function that
   the port compiles and the list lacks, that is an error too (exit 1), because the port's own code would have to
   call that function. A
   symbol inside overlay 4's data that belongs to another overlay is not a label of that data: one that only files of
   other overlays use, an unused one at an address where a function of another overlay starts, and a name `func_...`
   where such a function starts.
5. **It does not follow the overlay table.** The main program's data holds a table with one row for each overlay:
   where the overlay lies in the ROM, the address it is loaded at, and where its code, data and BSS end. The main loop
   hands a row to `func_8000073C`, which copies the overlay from the ROM. Its words that are the address of an
   overlay's first function are load addresses and limits, not calls, so the walk does not follow them. The tool's
   `OVERLAY_TABLE_LABELS` names the six `asm/data/` labels that hold the table. Any other word of the main program's
   data that is the address where an overlay function starts stops the tool, because nobody has decided what it means.
6. **It walks from the roots.** The walk starts at the functions the developer program calls itself: the main loop
   `func_80026888` and the four calls that open it (`func_80001340`, `func_80003420`, `func_800056C0` and
   `func_80003AB0`); `func_800119A4`, which builds the animation table, and `func_8000B280`, `func_8000B9B0`,
   `func_8000BAD8` and `func_8000B314`, which build the two wrestlers' records (on the N64 only the menus call these
   five); and overlay 4's entry `func_800D9960`. A file is compiled whole, so every name that any function of a listed
   file uses counts. The walk does not go into code that the port replaces: the Nintendo SDK apart from the parts the
   port keeps, and seven of the game's own files in `src/main` (the entry point, the first thread and the function
   that starts the main loop's thread, the scheduler's two task threads and a helper of theirs, and one file that
   nothing calls).
7. **It checks its inputs.** `build/game.ld` must define the same symbols as `build.json` and place each C object at
   its function's address in its segment: `build.py` writes it from `build.json`, so a difference means it is out of
   date. In the section "The functions" of [`docs/sdk_functions.md`](sdk_functions.md), every line that starts a
   table row must be the header, the line under it, or a row of seven cells that the tool reads in full: an address
   of eight upper-case hex digits, a name in backquotes, and a library from the table's ten values (`libultra`,
   `libultra (gu)`, `libultra (sched)`, `libultra (libc)`, `libmus`, `n_audio`, `libaudio`, `audio manager`, `KMC`,
   `?`). Each row must name a function of the main program at its address. Every line from the header to the first
   empty line or heading must be such a row (one that lost its leading `|` is an error, not a line to skip), and the
   table must have as many rows as `SDK_TABLE_ROWS` says (451 today): a row taken out can be caught only by that
   count, so the number must be changed when a row is added or taken out on purpose. A row the tool skipped, or a
   misspelt library, would quietly turn SDK code into game code or the other way round. Every name in the port's
   choices (below) must be one the decompilation has, because a misspelt name would change the list without an
   error.

The port's choices sit in one marked section at the top of the tool, each with its reason: the macros (`PC_DEFINES`),
the roots (`SETS`) and the overlays of each set (`SET_OVERLAYS`), the labels of the overlay table
(`OVERLAY_TABLE_LABELS`), the SDK code the port keeps (`KEEP_SDK_LIBRARIES`, `KEEP_SDK_FUNCTIONS`), the number of
rows of the SDK table (`SDK_TABLE_ROWS`) and the game files it replaces (`REPLACED_GAME_FILES`). The SDK code the port
keeps is libultra's gu library; `bcopy`, `bzero` and `func_80036600` (bcmp); `func_80040280` and `func_8003FFC0` from
the N64 compiler's runtime; and libultra's printf code with `strchr`, `ldiv` and `lldiv`.

`--explain FILE` prints the chain from the file back to a root: each line names the file, the file and line that use
it, and the name they use.

`--surface` prints, instead of the list, tab-separated rows whose first column says what they are:

| Row | What it holds |
| :-- | :-- |
| `replaced` | a replaced file and the names the listed files use in it. The port must supply them. |
| `crossing` | a place where a file of the main program uses a function of an overlay by name, with the function it means. The main program is always loaded and the overlay is not, so the port must make sure the overlay is there. The row also says when the file declares the name as a variable: it then reads the function's address as data (`func_8000AAF4`'s N64 code does this with `func_800F4BAC`, and its PC code no longer declares the name; on the N64 that address is a table of overlay 1 while overlay 1 is loaded). |
| `overlay data` | a data name in the overlays' address range that a file of the main program uses, and the overlays whose files use the same name |
| `table` | a data name whose function addresses the walk followed, with the functions |
| `overlay table` | a label of the overlay table, with its words that the walk did not follow |
| `not followed` | a label of data that holds function addresses and that no listed file uses, with the files that use it, and whether data that replaced files use reaches its words (if not, the tool has stopped with an error) |
| other rows | every name of each other kind: data (which the port must fill from the ROM), port names (declared only in `port.h` or `port_decls.h`), inline helpers of the headers, ROM addresses, addresses inside the main program's code that are not where a function starts, and an overlay's names for an address inside its own code that no file of another overlay uses (`D_80143CE6`: overlay 4 reaches a table of its data from an address below the table) |

### Exit status

- 0: the list is complete (`--explain`: and the file was reached).
- 1: a name could not be found, a listed file uses a name of an overlay that the program does not have, or a word of
  data that holds a function's address is reached by nothing (or only by replaced code, while it names a function the
  port compiles and the list lacks), so the list may be short or the program could not link.
  Each error names the file and line, or the data, its label and the first word's place. (`--explain`: also when the
  file was not reached.)
- 2: the inputs are missing or disagree, for example `build/game.ld` does not match `build.json`, a label splits a
  table of function addresses, an overlay's address lies in a label that `OVERLAY_TABLE_LABELS` does not name, a row
  of the table in `docs/sdk_functions.md` cannot be read, the table has another number of rows than `SDK_TABLE_ROWS`,
  or a name in the port's choices is not in the decompilation.
  Also a wrong command line, and a fault in the tool itself.

### Output for a build system

```
python3 tools/port_filelist.py --set match --output FILE --depends FILE
```

`--output` writes the list to FILE instead of standard output. `--depends` writes the files the list depends on, one
absolute path per line, for CMake's `CMAKE_CONFIGURE_DEPENDS`: every file the tool read (each C file that `build.json`
names, the headers they include, the data files, `build.json`, `build/game.ld` and `docs/sdk_functions.md`) and the
tool itself. Both files must lie outside the decompilation. They are written only when the list is complete, and only
when their text changes, so that a build system watching them does not run again for nothing.

### The kept lists, for a machine with no ROM

A clone of this repository has no `asm/data/` and no `assets/` (`build.py` makes them from the ROM, and git ignores
them), so the tool cannot run there: it stops with `error: asm/data: no data files`. Final Mutiny's CI and its
releases build on such machines. So the decompilation keeps the lists the tool last worked out, one per set that
Final Mutiny builds, and the tables of function addresses that the call check needs (below):

| File | What it keeps | Written by |
|------|---------------|------------|
| `port/game_files_match.txt` | the files of `final-mutiny-match`, the developer match | `python3 tools/port_filelist.py --set match > port/game_files_match.txt` |
| `port/game_files_boot.txt` | the files of `final-mutiny`, the whole game | `python3 tools/port_filelist.py --set boot > port/game_files_boot.txt` |
| `port/call_tables_boot.txt` | the tables of function addresses of the set `boot` | `python3 tools/port_calls.py --set boot --tables > port/call_tables_boot.txt` |

They hold only paths of this repository's C files and names of its labels and functions, nothing of the ROM.

Write them again, in this folder and on a machine with the ROM's data, and commit them with the change, whenever a
change adds, removes or renames a game file, changes which functions a file calls or which data it uses (a new call
can pull in a file), changes `tools/port_filelist.py`'s choices (its roots, `REPLACED_GAME_FILES`, the stand-ins), or
renames a function or label that a table holds. Final Mutiny's configure runs the tool where it can and warns when a
kept list differs from what the tool works out now, and its tests `game_files_kept_match` and `game_files_kept_boot`
fail then; `tools/port_calls.py` stops when `port/call_tables_boot.txt` disagrees with the ROM's data. Where the tool
cannot run, Final Mutiny compiles the kept lists as they are.

### The self-test

`--self-test` checks that the tool notices the mistakes that would otherwise only make the list shorter or wrong,
without an error. It notes every file the tool reads, copies exactly those files into a temporary folder once for each
control, changes each copy in one way, runs the tool on every copy as a separate program and checks how each run ends:

1. The copy unchanged: exit status 0, the same list as the decompilation itself, and in the summary the tables
   `D_80145A10` and `D_80144CF0` with every function their data holds.
2. `D_800DEDE0`, another name of `func_800DEDE0`, removed from `build.json` and `build/game.ld`: exit status 1, an
   error at the line of `src/ovl4/func_800DE58C.c` that calls it, and `src/ovl4/func_800DEDE0.c` gone from the list.
3. The table `D_80145A10` removed from both: exit status 1, an error at the line of `src/ovl4/func_800F03F0.c` that
   calls through it, and files of the table's functions gone from the list. (The tool may also say that nothing
   reaches the table's words, which now lie in the label before it.)
4. A label added 0x10 bytes into the table `D_80144CF0`, in both: exit status 2 and the error that a run of function
   addresses goes on from `D_80144CF0` into the new label (beside it, the error that nothing reaches the words after
   the new label is allowed).
5. A label added in both just after the first empty entry of `D_80144CF0` that a function address follows
   (`D_80144E44`): exit status 1, only the error that nothing reaches the function addresses in the new label, and
   files of the functions after it gone from the list.
6. A PC-only name, `port_filelist_pc_only`, declared in `include/port_decls.h` alone and used in a function added to
   `src/main/func_80001340.c`: exit status 0 and the same list as the decompilation itself.
7. The same copy, with the tool's reading of `port_decls.h` left out (the option `--skip-port-decls`, which exists only
   for this control): exit status 1 and an error at the line that uses the name. This proves that the name is found
   through that reading.
8. A call of `func_800D9960_ovl1`, overlay 1's entry, added to `src/main/func_80001340.c`: exit status 1 and an error
   at that line, which says that the function is in overlay 1.
9. A call of `func_800E74B8` added to the same file. `build.json` keeps that name for overlay 1's
   `func_800E74B8_ovl1`, and overlay 4 has the middle of a function at that address: exit status 1 and an error at
   that line.
10. A new label started inside `D_80052DB0`, a label of the overlay table, in `asm/data/41170.data.s`: exit status 2
    and the error that an overlay's address lies in a label that `OVERLAY_TABLE_LABELS` does not name.
11. `D_800F2954 = 1;` added to `src/ovl4/func_800D9960.c`. The name lies inside overlay 4's code, and files of
    overlays 1, 2 and 3 use it for overlay 1's data: exit status 1 and an error at that line.
12. A call of `func_80144FE0` added to `src/main/func_80001340.c`. The name is overlay 3's function, at an address
    that lies in overlay 4's data: exit status 1 and an error at that line.
13. In `docs/sdk_functions.md`, the first row of the table without the backquotes around its name, the second with
    the last character of its library cut off (today `libultra (sched`), and the third without its leading `| `: exit
    status 2 and an error at each of the three lines.
14. In `docs/sdk_functions.md`, the last row of the table whose name the port's choices do not name taken out: exit
    status 2 and one error, that the table has one row fewer than `SDK_TABLE_ROWS`.

The self-test gets what it compares with without the tool's own readers: the line that a control expects from a plain
text search of the copy (a line of that file where the name appears inside braces, comments left out), the file of the
function that the other name stands for from `build.json`, the functions of each table and its first empty entry from
the bytes of the data, and the lines of the broken rows and the row taken out from a text search of the page.
It exits with 0 when every control behaved as expected, 1 when one did not, and 2 when the tool cannot run on the
decompilation itself. It writes nothing into the decompilation.

### Whole overlays

The port compiles all of overlay 4, so the set `match` lists every C file of it that the port compiles, also the 19
that the walk does not reach from the roots (small functions that no call and no table of the developer program
names). `SET_WHOLE_OVERLAYS` at the top of the tool names the overlays treated so. Their unreached files are added
when the walk is done, each as a root of its own, and what they use is followed like any other file's; `--explain`
says so for such a file, and the summary counts them. `--roots-only` leaves them out and lists only what the roots
reach (1,261 files today, of 1,280). The self-test runs its controls with `--roots-only`, because they test the
walk, and first checks that the full list is what the roots reach plus every other compiled file of the overlay.

### Stand-ins

A set's program can name functions of an overlay that it does not have, on paths that run only beside that overlay:
overlay 1's calls into overlays 3 and 5 in the set `devboot`, and in the set `match` overlay 1's entry, which
func_800007AC's PC code names for the time overlay 1 is loaded. `STAND_INS` at the top of the tool lists them for each
set. The port gives each one a stand-in that stops the program with its name (Final Mutiny's `src/stand_ins_boot.c`
and `src/stand_ins_match.c`). A listed file's use of such a function is then no error and is not followed; `--surface`
lists each as a `stand-in` row with the files that use it, and the summary counts them. A name in `STAND_INS` that is
not a function of an overlay outside the set stops the tool (exit status 2). A new call into such an overlay is still
an error until it is added there and the port has its stand-in.

### Experiments

`--root FUNCTION` (repeatable) starts the walk from other functions than the set's roots, and `--redirect OLD=NEW`
reads every use of the name OLD as NEW. They are for trying other starting points: the summary then calls the set
custom and adds no file for `SET_WHOLE_OVERLAYS`, and a build system runs `--set match` without them. For example,
this shows which files the list loses when
the port replaces the main loop (it loses the loop's own file and the two functions that load an overlay and call its
entry):

```
python3 tools/port_filelist.py --root func_80001340 --root func_80003420 --root func_800056C0 --root func_80003AB0 \
    --root func_800119A4 --root func_8000B280 --root func_8000B9B0 --root func_8000BAD8 --root func_8000B314 \
    --root func_800D9960
```

## Checking one file: tools/port_check.py

The port compiles the game's own C from this tree, so a change for the PC must leave the N64 build exactly as it was
and must also compile on a 64-bit PC. `tools/port_check.py` proves that one file at a time, so several people can work
on different files at once without running `build.py`:

```
python3 tools/port_check.py src/main/bcopy.c     # the files given
python3 tools/port_check.py --changed            # every file under src/ or include/ changed since the last commit
python3 tools/port_check.py --set match -j 2     # checks 3 and 4 for every file of tools/port_filelist.py --set match
```

Every file gets four checks against git's last commit (HEAD):

1. **N64 view.** The text the N64 compiler reads, with every `TARGET_PC` block taken out, must be the same as HEAD's.
   The handle macros of `port.h` (above) are first put back to the text they stand for.
2. **N64 object.** KMC GCC compiles the file and HEAD's version as `build.py` does; both objects must hold the same
   code, relocations, data and symbols.
3. **PC compile.** gcc and clang compile the file with the port's flags (`PC_FLAGS` in the tool): no errors, and no
   warning that HEAD's version does not also have.
4. **No asm.** No `asm` is left in the text the PC compiles: an x86 assembler accepts some MIPS instructions as other
   instructions, so a compile alone cannot catch it.

Check 1 fails for a new file, which has nothing at HEAD to compare with, and for a header whose N64 text changes on
purpose (as `common.h`'s did when it began to include `port.h`): only `build.py` can prove those.

## Checking the calls between game files: tools/port_calls.py

A game file often calls a function through a declaration of its own, and that declaration can differ from the
function's definition: an `s32` where the function takes a pointer, an `s32` holding a float's bits where it takes an
`f32`, no parameters where it takes two, a result where the function returns nothing. On the N64 such a call still
does what the original did: pointers, integers and floats are all 32 bits there, and most arguments travel in the same
four 32-bit registers (the O32 calling convention). The decompilation keeps these declarations because the N64 code
it must match depends on them.

A 64-bit PC is different. With the System V calling convention (x86-64 Linux) pointers are 64 bits and floats travel
in registers of their own, so the same call can cut a pointer to 32 bits or give the function a different number.
64-bit Windows (the Microsoft x64 convention) adds two more ways:

- A caller sets only the bits of the type its own declaration gives an argument. So an argument narrower than its
  parameter arrives with the rest of the register unset (class F3 below). The System V compilers widen an 8- or 16-bit
  argument to 32 bits first, so the same call works on Linux.
- Only the first four arguments travel in registers; the rest go on the stack, 8 bytes each, of which the caller
  writes only its own type's. A literal 0 passed as an `s32` where the function reads a pointer fills only the
  pointer's lower half (class A3). System V passes the first six integers and pointers in registers, where the 0
  becomes NULL.

[`tools/port_calls.py`](../tools/port_calls.py) finds every such call in the developer program's files and rates what
it would do. It is adapted from the tool of the same name in the WCW/nWo Revenge decompilation, written for that
game's PC port, Turnbuckle Dive. Run it in this folder:

```
python3 tools/port_calls.py --jobs 2                          # every call rated crash or wrong value, and a summary
python3 tools/port_calls.py --jobs 2 --tsv /tmp/calls.tsv --externs /tmp/externs.tsv   # every flagged row; externs
python3 tools/port_calls.py --jobs 2 --allow FILE             # FILE lists rows that wait for a later step
python3 tools/port_calls.py --jobs 2 --only src/main/func_8000BAD8.c   # report only the calls made in the files named
python3 tools/port_calls.py --tables                          # the tables of function addresses (below)
```

All the files go after one `--only`: a second `--only` replaces the first. `--files-from LIST` gives the file set as a
list of paths, one per line, instead of asking `tools/port_filelist.py`. `--set NAME` picks another program of
`tools/port_filelist.py` (`match`, `boot`, `devboot`, `menus`). `--quiet` prints the summary only. `--decomp DIR`
checks the decompilation in DIR (a copy, for example) instead of the one the script sits in. `--clang` and `--jobs`
choose the clang to run and how many files it reads at a time.

It needs clang (checked with clang 18) and Python 3.8 or later with only its standard library. It writes nothing but
the files named with `--tsv` and `--externs`, and those must lie outside the decompilation, or in a folder of it that
git ignores (such as `notes/`). A full run takes about 40 seconds with two clang processes at a time (`--jobs 2`) on
a quiet machine, and up to 90 on a busy one. `--jobs` defaults to the number of CPU threads, so give it on a machine
that others share.

Its exit status is 0 when no row is rated crash or wrong value, apart from those the allow file lists; 1 when one is;
and 2 when it cannot run: no clang, no file set, an incomplete file set (below), a call that only an overlay outside
the program can satisfy, a call of a name that is no function (below), a file of such an overlay in the set, a file
clang gives no syntax tree for, a reported file whose N64 view clang gives no syntax tree for, a malformed allow file,
the set's `port/call_tables_SET.txt` out of date (or missing where the ROM's data is missing too), `PC_FLAGS` that
differ from those of `tools/port_check.py`, or a fault in the tool itself. A `--tsv` or `--externs` file inside the
decompilation, where git does not ignore it, also stops the tool before it writes anything.

### Overlays

The main program is always in memory. The five overlays are copied into memory when needed, at two load addresses, so
one address can be the start of a function in several overlays: `0x800EE640` holds `func_800EE640` in overlay 4 (the
match) and `func_800EE640_ovl1` in overlay 1. The developer program has the main program and overlay 4 only
(`SET_OVERLAYS` at the top of `tools/port_filelist.py`), and the tool reads where each overlay lies from
`build.json`'s segments.

A name is read as the calling file sees memory. A file of the main program sees the overlays that the program has; a
file of an overlay sees its own overlay first. So the main program's calls into overlay 4 by address names
(`func_800007AC` calls `func_800D9960`, `func_8001BDDC` calls `func_800EE640` and `func_800EE69C`, `func_80015540`
calls `func_8012DDD8`) are rated against overlay 4's definitions, and the summary lists them. Overlay 4's names spell
out their address, so in a program without overlay 4 the same name stands for the function that an overlay of that
program has at the address: `func_800D9960` would be overlay 1's entry `func_800D9960_ovl1` in a program with overlay 1.
A name with an overlay's mark (`_ovl1`) names that overlay's function alone. A call that only an overlay outside the
program can satisfy (a function of overlay 1, or a name at an address where only overlay 1 has a function) stops the
tool with exit status 2 and names the file and line: the set is incomplete, or the file is wrong.

### Tables of function addresses

Two calls in overlay 4 pick the function they call from a table of function addresses in overlay 4's data:
`func_800E5890` calls through `D_80144CF0`, which holds 182 different functions, and `func_800F03F0` through
`D_80145A10`, which holds 111. Each function a table holds is rated against the type the call uses, so a call through
a table counts once for each function it reaches. The main program's data has two more tables, `D_80052E74` and
`D_80053140` (libmus's), which no file of the set calls through.

A table is a name in data that the ROM fills (the `.word` lines of `asm/data/`, or `assets/ovl4_data.bin`), whose
32-bit words, from the name's address up to the next label, include addresses where functions start. The labels of
overlay 4's data are the `build.json` symbols inside it, without those that belong to another overlay. That is how
`tools/port_filelist.py` cuts the data too, and the two tools find the same functions in each table. (A name
`func_...` where a function of another overlay starts is never a label of overlay 4's data, whoever uses it:
`func_80144FE0`, another name of overlay 3's function, lies inside the table `D_80144CF0`.) The words of the overlay
table (`OVERLAY_TABLE_LABELS` in `tools/port_filelist.py`) are load addresses, not calls, and are not followed.

That data comes from the ROM: the first run of `build.py` extracts it. A file `port/call_tables_SET.txt` (`SET` the
set's name) keeps the functions each table holds as that set's program sees them, so that the tool can check those
calls where there is no ROM (Final Mutiny's releases). Each set has its own, because the overlays a program has decide
which data it holds and which functions a table's words reach. The decompilation keeps `port/call_tables_boot.txt`,
for the whole game, which Final Mutiny's releases check ("The kept lists, for a machine with no ROM", above). Where the
data is there, the tool reads the tables from it; if the set's list is there too, it stops when the list says
otherwise, and if the list is missing, the summary says so. Where the data is not there, the tool reads the list, and
stops when one of its names is no longer in `build.json`. `--tables` prints the list: one line per function, with the
data it lies in (`main` or an overlay's data, such as `ovl4_data`), the table and the function, separated by tabs. The
list holds only names of the decompilation's labels and functions. Write it with

```
python3 tools/port_calls.py --set boot --tables > port/call_tables_boot.txt
```

and write it again after renaming one of those functions or tables.

### How it works

1. It takes the file set from `tools/port_filelist.py --set match`, or from `--files-from`.
2. clang reads every C file of the main program and of overlay 4 with the port's flags (`PC_FLAGS` at the top of the
   script, the same as in `tools/port_check.py`; the tool stops if they differ) and dumps each file's syntax tree as
   JSON. From it the script takes every function definition, with its parameters and how the function uses each one;
   every call, with the types the caller sees for the function and for each argument, and what the expressions around
   the call do with its result; and every extern variable declaration, with the lines that use it.
3. For each call made in the set it finds the definition the call reaches, as the N64 link does and as the calling
   file sees memory (above): a static function of the caller's own file first, then the global function of that name,
   then a function's other name (an `__attribute__((alias))`, or a name that `build.json`'s `symbols` puts at a
   function's address, such as `func_80000460` for `main`). A call through a table of function addresses reaches every
   function the table holds.
4. For every argument it works out where the caller puts it and where the definition reads it, on the N64 (the first
   four argument words in `$a0` to `$a3`, an 8-byte value starting on an even word, and the first two arguments in
   `$f12` and `$f14` instead when they are floats and only floats come before them) and on the PC (integers and
   pointers in six integer registers, floats in eight `xmm` registers, the rest on the stack). It also compares integer
   widths and the result. Each difference is a finding with a class and an effect; a call's effect is that of its
   worst finding. A struct passed or returned by value is compared by its layout on the PC (its size, and the offset,
   size and kind of each integer, float or pointer in it), not by its type's name, because each game file defines its
   own structs, often under the same name.
5. A difference in a parameter does not matter when the function never reads that parameter before writing it: the
   function then uses it as a local variable. The tool follows every path through the definition (both sides of an
   `if`, every `case`, `goto`, and a loop body that may not run at all) and counts any mention of the parameter other
   than the left side of `=` as a read. When the function switches on another parameter that it never changes, and the
   call passes that parameter as a constant, only the paths of the matching `case` (or of `default`) count. Such a
   difference is rated Z, harmless. Reasoning about the values of bits is beyond it: `func_800E9A54` sets its third
   parameter under each of nine flags, and the tool cannot see that one of them is always set on that path.
6. clang also reads each reported file the way the N64 compiler does (`N64_FLAGS`: no `TARGET_PC`, so the file's own
   declarations count; 32-bit MIPS; C89, in which a call to an undeclared function declares it), and pairs each call
   with the same call there: the call to the same function on the same line, or failing that the call in the same
   place among the calls to that function from that function, when both views make the same number of them. A
   function that `port.h` renames for the PC (`bzero` becomes `port_bzero`) is paired under its N64 name. An argument
   that the PC declaration converts from an integer to a float is flagged C1 when the N64 view does not convert it
   too: the N64 passed the integer's bits, which the function reads as a float, and the PC passes the integer's value
   (100.0f's bits arrive as 1120403456.0f). It is not flagged when the N64's own declaration has a float there, or for
   a literal 0. A call written only for the PC, with no N64 partner, is flagged when the integer is a float read
   through an integer pointer, an extern variable another file declares as a float, or a constant of 2^24 or more.
   Other forms in such a call, such as an `s32` local that holds a float's bits, are not seen; a call written only for
   the PC should pass the `f32` itself. The summary line "calls with no partner in the N64 view" counts and names the
   calls that found no partner.
7. A call to a function outside the set must reach code that the port replaces, as the choices at the top of
   `tools/port_filelist.py` name it: Nintendo SDK code listed in [`docs/sdk_functions.md`](sdk_functions.md), which
   the port replaces with its own code or LUS's, or one of the game files that it replaces with its own version. Any
   other function outside the set means that the set is incomplete, and the tool stops with exit status 2. A call of a
   name that is no function of the program (a name nothing defines, or a `build.json` symbol where no function starts)
   stops it too, unless `include/port.h` or `include/port_decls.h` declares the name (the port supplies it) or it is
   one of the compiler's `__builtin_` functions.
8. A call through a function pointer is flagged when the pointer is made from an integer, or read through a pointer to
   integers, as from a table declared `u8[]` or `s32[]`.
9. Each extern variable a file of the set declares is looked up like a call's name. When the name is a function of the
   program, the declaration becomes a row of class N (below).

### Effects and classes

The effects:

- **crash**: a pointer is cut to 32 bits, or the function reads a pointer from a place that holds something else.
- **wrong value**: the function gets, or the caller gets back, a different number than on the N64.
- **clang-only**: an integer argument wider than the parameter. GCC at any optimisation and clang at `-O0` narrow it in
  the called function, as the N64 code does; clang at `-O1` and above counts on the caller to have narrowed it.
- **harmless**: the two sides differ, but the PC does what the N64 does.
- **SDK**: the function is Nintendo SDK code that the port replaces. The decompilation's C of an SDK function often
  declares a pointer parameter as `s32`, as the N64 code it matches allows, where the port's version takes the
  pointer, so the function's own types do not decide. A finding on the caller's side counts whatever the port's
  version takes: an integer passed where the function reads a pointer (A2, A3), a pointer result read as an integer
  (B), or a missing argument (D). Such a call is rated crash or wrong value like any other.
- **replaced**: the function is game code that the port replaces with its own version, which decides.
- **not rated**: clang reported an error inside the call, so the call cannot be read. The compile check covers it.

Crash and wrong value block: they give exit status 1. The classes:

- **A1**: the caller passes a pointer into an integer parameter: the function keeps its low 32 bits.
- **A2**: the function reads a pointer where the caller passes an integer (a pointer cast to `s32`, an `s32` variable
  or field, a constant), or a literal 0 on the stack, which leaves the pointer's upper half unset.
- **A3**: a literal 0 where the function reads a pointer, as the fifth argument or later. Harmless with System V,
  which passes it in a register, where the function sees NULL; 64-bit Windows passes it on the stack, where the caller
  writes only the 4 bytes of an `s32`, and the pointer's upper half keeps whatever was there.
- **B**: the function returns a pointer and the caller reads an integer, or the reverse. Harmless when the caller
  reads an integer result as a pointer but converts it straight back to an integer no wider than the result
  (`(s32)f()`): only the bits the function set are left.
- **C1**: a float and an integer in each other's place: the N64 passes both in the same register, the PC in different
  ones. Also an integer that the caller's PC declaration converts to a float by value where the N64 passed the integer
  itself (step 6), and the reverse: a float converted to an integer by value where the N64 passed the float's bits.
- **C2**: a 64-bit argument after the N64's alignment pad: on the N64 a 64-bit argument starts on an even register, so
  a definition can have an unused parameter that only fills the gap; on the PC the arguments after that parameter move.
- **D**: the function reads a parameter that the caller does not pass. Often the N64 code leaves the value in the
  register on purpose, from earlier in the caller.
- **E**: the caller uses the result of a function defined to return nothing: on the N64 the register still holds what
  the function's last call returned, on the PC it holds no defined value. A crash when the caller uses it as a
  pointer, a wrong value otherwise.
- **F1**: an integer argument wider than the parameter (clang-only).
- **F2**: a narrow result (`s16`, `u8`) read as `s32`. Used at full width it is a wrong value: GCC at any optimisation
  and clang at `-O1` and above leave the register's upper bits unset. It is harmless when only its low bits can
  matter: converted back to its own width or narrower, stored into a variable or field of that width or narrower
  (with `=`, or with `+=`, `-=`, `*=`, `&=`, `|=` or `^=`), masked with a constant within that width, or shifted left so
  far that only those bits are left, perhaps after `+`, `-`, `*`, `&`, `|`, `^` or `~` with other values. A value kept
  in a wider variable and masked later is beyond it: `src/ovl4/func_800E2344.c` keeps a `u16` result in an `s32` that
  it only ever uses as `a1 & 0xFFFF`, and its two rows are rated wrong value.
- **F3**: an integer argument narrower than the parameter: an `s8` or `s16` where the function reads an `s16` or
  `s32`. A wrong value on 64-bit Windows, where the caller sets only the argument's own bytes and the function reads
  the rest of the register as it was left. Harmless with System V, whose compilers widen the argument to 32 bits first.
- **G**: a call through a function pointer made from an integer or read from a table of integers.
- **H**: a struct passed or returned by value whose layout on the PC differs between the caller's type and the
  definition's (step 4). A crash when one side's value travels in registers and the other's in memory (System V puts a
  struct of more than 16 bytes in memory; 64-bit Windows passes any struct but one of 1, 2, 4 or 8 bytes by
  reference), and for a result when only one side expects it through a hidden pointer, which moves every argument; a
  wrong value otherwise. Two struct types with the same layout under different names are not flagged
  (`func_80026888`'s `S24` and `func_8000073C`'s `Q`, both nine `s32`). A struct whose layout the tool cannot work
  out (a bitfield, a packed or aligned struct) is flagged as a wrong value.
- **N**: not a call: a file declares a function's name as a variable. `src/main/func_8000AAF4.c` declares
  `extern u8 func_800F4BAC[]` and reads a table at `func_800F4BAC + 0x524`; on the N64 that address lies in overlay
  1's data while overlay 1 is loaded, but in the developer program the name is overlay 4's function, so on the PC the
  file would read the bytes of compiled code. A wrong value when the file uses the name, harmless when it only declares
  it. The row stands at the declaration's line, beside the call rows. That file's PC code no longer declares the
  name, so the developer program has no such row today.
- **O**: another difference in how a value travels (64-bit and 32-bit integers, a float where a double is read, a
  float passed through a declaration without `...` to a function that takes variable arguments, and an argument that
  System V's two kinds of registers bring to the place where the function reads it, as on the N64, but 64-bit Windows,
  which places each argument by its number in the list, does not).
- **Z**: a difference without effect: a literal 0 for a pointer passed in a register, more arguments than the function
  reads, a parameter the function never reads or never reads before writing it (step 5), an integer cast to a pointer
  and read back as an integer.
- **X**: a compile error inside the call.

Each blocking row is printed as `FILE:LINE: effect: callee (class and its name): reason`, and the summary counts the
rows by class and effect; a call through a table counts once for each function it reaches. The `--tsv` file has one
row per flagged call and per class N declaration: its location, the caller, the callee, the class, the effect, the
declaration the caller sees, the definition and where it is, the reason, the allow file's reason if it lists the row,
and the call's text. A function that `port.h` renames is named by its PC name there (`port_bcopy`).

The check reads what clang can build. In a file that does not compile for the PC yet, a call inside code that clang
throws away is not seen, so the rows are complete only for files that compile.

### Prototypes on PC

The fix for a flagged call is a PC declaration with the definition's types: in `include/port_decls.h` when many files
call the function, or in a `TARGET_PC` block of the caller's file, with the N64 keeping its own declaration, on which
its code depends:

```c
#ifdef TARGET_PC
/* PC: the parameter and return types of the definition (docs/port.md, "Prototypes on PC"). */
s32 func_800266E4(void *s, u32 val, s32 n);
#else
s32 func_800266E4(s32 *, s8, s32);
#endif
```

The C conversion to the wider type then makes the PC pass every bit the function reads, on both conventions. Where the
N64 code relies on a value left in a register (D, E), or on a pointer kept in an `s32` (A1, A2, B), the PC needs
code of its own, not only a declaration. Classes F3 and A3 exist because of two crashes of Turnbuckle Dive's Windows
build in November 2026: a slot number of -1 passed as an `s8` where the function read an `s16` arrived as 255, and a
literal 0 passed as an `s32` fifth argument where the function read a pointer left the pointer's upper half from
earlier calls. No Mercy's `func_80012130`, the twin of the function in the second crash, gets the same literal 0 from
`func_8013140C` today.

### Calls in files that do not compile

A call that stops compiling is no longer rated crash or wrong value, so the blocking total falls without anything being
fixed. The summary's last line therefore says how many files clang cannot compile for the PC, how many calls in them
are not rated (class X), and how many have no row but stand on a line with a compile error. The work is done only when
both lines say 0.

### The allow file

The allow file lists rows rated crash or wrong value that wait for a later step, one per line: the location
(`src/main/x.c:12`), the callee as the report names it, the class (`D`) and the reason, separated by tabs:

```
src/ovl4/func_800E5890.c:195	func_800E9A54	D	one of the nine flags is always set on this path
```

Lines that start with `#` are comments. A listed row is not printed and does not block; the summary counts it, and
the `--tsv` file shows the allow file's reason in its `allowed` column. An entry allows only a row of its own class, so
a new finding of another class at the same call still blocks; one entry covers every call of that callee on that line.
An entry that matches no blocking row is printed on standard error.

The decompilation's allow file is [`port/calls_allow.txt`](../port/calls_allow.txt): give it with `--allow
port/calls_allow.txt`. It holds the three known false alarms named above (one in `src/ovl4/func_800E5890.c`, two in
`src/ovl4/func_800E2344.c`). An entry is tied to its line number, so it must be corrected when its file changes.

### The extern table

The `--externs` file lists the extern variables that the set's files declare with more than one type: for each, its
kind, how many files declare it, and each type with its number of declarations and an example:

| Kind | Effect on the PC |
| :-- | :-- |
| pointer and integer views | a 64-bit pointer read or written through a 32-bit view |
| struct and other views, different struct views | the offsets move if a struct holds a pointer |
| different widths | a narrower view reads other bytes on a little-endian PC |
| same width | none for the variable itself: signedness, `f32` and `s32` views of the same bits, an array or a scalar |

"None" is about the variable alone: a call that passes a same-width variable's `s32` view to a float parameter is a C1
row in the call report.

## Checking the records the files share: tools/port_layouts.py

Most of the game's data is read by many files, each through a struct of its own or through plain offsets, such as
`*(s32 *)(p + 0x2C)`. On the N64 all these views fit the same bytes. On a 64-bit PC an address takes 8 bytes, so a
struct that holds one moves every field behind it, while a plain offset stays. A file that reads the old place or the
old row size compiles without a message and reads other memory.

[`tools/port_layouts.py`](../tools/port_layouts.py) finds those files. Run it in this folder:

```
python3 tools/port_layouts.py --jobs 2 --allow port/layouts_allow.txt    # every finding, and the summary
python3 tools/port_layouts.py --jobs 2 --quiet                # the summary, with the counts for each record
python3 tools/port_layouts.py --jobs 2 --record man           # one record; repeatable, "other" is everything else
python3 tools/port_layouts.py --jobs 2 --only src/ovl4/x.c    # only what these files do
python3 tools/port_layouts.py --jobs 2 --tsv FILE             # every finding as a table too
python3 tools/port_layouts.py --jobs 2 --self-test            # the tool's own check, on a copy
python3 tools/port_layouts.py --jobs 2 --llp64                # also every long the files name (64-bit Windows)
```

It needs clang (checked with clang 18), Python 3.8 or later with only its standard library, `tools/port_calls.py`
beside it, and the ROM's data that the first run of `build.py` extracts (`asm/data/` and `assets/`). A run takes about
a minute with two jobs on a quiet machine, and the self-test about four. It always reads all files: `--record`
and `--only` choose what it reports. The exit status is 0 without a finding, 1 with one, and 2 when it cannot run.

### The records and their rules

The table `RECORDS` at the top of the script names the game's records that hold addresses: their size on the N64, the
variables that hold them, their address fields, and one of two rules.

- **The N64's layout, with handles.** Every offset, width and row size stays as on the N64. An address field stays 4
  bytes wide and holds a handle, which `PTR_TO_SLOT` makes and `SLOT_TO_PTR` resolves ([port.h](#what-porth-provides)).
  These are the records `man`, `task`, `brain`, `linked` and `sprite`; hundreds of files read the first two.
- **A PC layout, with pointers.** One type in `include/port.h` or `include/port_decls.h`, which `"type"` names. The
  tool lays that type out a second time with 4-byte addresses, which must give the N64's size, and so knows the PC
  offset of every N64 one. While neither header has the type, it can only compare the files with each other, and the
  summary says so. A field that does not follow the N64's size needs an entry in `"sizes"`, and bytes at the N64
  record's end that the type leaves out one in `"tail"`.

Records are found by address, not by name: a file that calls the man `Obj` or reads him through a `char *` is checked
like any other. The names in the table are the tool's own.

A record's `"arrays"` lie in the main program's memory or in overlay 4's. Arrays in another overlay's memory go under
`"overlay arrays"`, by overlay number: overlay 1's and 2's scene nodes, which the main program walks and draws as its
own, and overlay 2's records that hold a node (`picture`, `quad`, `model`). They count only in a memory configuration
that has their overlay loaded, because overlays that are never loaded together put other data at the same addresses.
An array can go by its overlay's collision name, such as `D_80150640_ovl2`.

### Classes

| Class | What is wrong |
| :-- | :-- |
| a | Two files disagree on the PC about a field's offset or width or an object's row size, or a file differs from the record's PC type. Also a variable that names a place inside records whose PC layout moves (`D_801532F4` is +0x14 of `D_801532E0`), and a place in a variable that is another address on the PC than on the N64 (a macro with a wrong offset). |
| b | An address goes through fewer than 8 bytes: a narrower field, also when the code only clears it, or a cast. A handle field is right with 4 bytes; a file that keeps a whole address in it is of class d or e. |
| c | An access outside its object on the PC: past the end of a heap block, a local, or a variable as its declarations size it; into another variable that holds addresses, reached by its distance on the N64; or an 8-byte address stored over a neighbour that the code uses. |
| d | A record that keeps the N64's layout has another offset, width or row size on the PC. |
| e | A handle field gets an address without `PTR_TO_SLOT`, or a handle is used as an address without `SLOT_TO_PTR`, moved by arithmetic, or converted twice. |
| f | Two widths: the same bytes are read or written as numbers of different sizes, in one file or in two. Or a struct has bit-fields (below). |
| w | With `--llp64`: a `long` that a game file or a game header names, in a declaration, a cast or a `sizeof`. It has 4 bytes on 64-bit Windows and 8 on Linux (below). |

64-bit Windows: the tool reads the files for Linux, where `long` has the size of an address, and takes every `long` it
meets for one. All of them come from the C library's `size_t`, `uintptr_t` (`uptr`), `intptr_t`, `ptrdiff_t` and
`int64_t`, which keep 8 bytes on 64-bit Windows too; everything else the game's PC code uses has the same size on both.
So the findings above hold for Windows unchanged as long as no file names a `long` of its own, and `--llp64` checks
that: it reads each file as the preprocessor gives it for 64-bit Windows and reports every such `long` (class w).

A finding covers one file, one field and one kind of mistake, and lists the lines. The allow file holds findings that
wait for a later step, one per line, separated by tabs: the file, what the finding names (`man +0x310`, `node row`), the
class and the reason. It names no line numbers, so edits elsewhere in the file do not break it. An entry that matches
nothing is printed on standard error. The decompilation's is [`port/layouts_allow.txt`](../port/layouts_allow.txt); with
it the run should end with exit status 0.

Two lists in the summary are no findings but tasks for the port, which defines the game's variables. `--tsv` has both
in full, as rows of class `port data` and `note`:

- Variables that a file declares as one value and passes by address to code that reads a table there. The code is right
  when the port defines the table at its full size; the list gives the bytes that the tool sees used, which can be
  fewer than the table has.
- Variables that the code reaches from one another by their distance on the N64, and names for places inside records
  that keep the N64's layout. The port must give them that place.

### Two widths for the same bytes

The N64 keeps the highest byte of a number first, a PC the lowest. A number that is written and read in one width is the
same on both. Code that writes two `u16` and reads them as one `u32`, or reads the last byte of an `s32` as a `u8`, gets
other bits on the PC. Data that the port fills from the ROM has the same problem, because the port can turn each place
around in one width only. Class f finds these places, through structs, unions, casts, pointers in tables, copies between
structs of different types, and loops over the bytes of wider numbers.

The PC text of such a place names the part of the value that is meant, worked out from the number and not from its bytes
in memory. The line above it says which part that is:

```c
#ifdef TARGET_PC
            /* PC: the N64 reads the two 16-bit fields at +0x80 and +0x82 as one number. 0x2400000 and 0x400000 lie
             * in its high half, which is h80: 0x240 and 0x40 there. */
            if ((q->bF6 & 5) || (q->h80 & 0x240) == 0x40) {
#else
            if ((q->bF6 & 5) || (*(s32 *)&q->h80 & 0x2400000) == 0x400000) {
#endif
```

A finding is given to the files that use the rarer width, and names the files with the usual one. It is not always a
mistake. Three forms are right and left out: places that only take numbers whose bytes are all the same (0 and -1),
where that number covers the whole place; bytes of data that `READ_BE16` and its relatives read, which keeps the N64's
order; and the commands of the PC's display lists, which have a layout of their own. Other right places stand in the
allow file, each with its reason: a colour that is copied as it is, or an array that a file declares longer than its
index goes.

Bit-fields are reported as they stand. The N64's compiler gives the first field of a storage unit its highest bits, gcc
and clang the lowest, so a struct with bit-fields means other bits as soon as anything else sees the unit: the ROM, a
file that uses masks, or a copy to a wider field. None of the developer program's files has one. The only struct with
bit-fields in this tree is in `src/main/func_8000CEEC.c`, which that program does not compile.

### How this check works

1. clang prints each file's syntax tree twice, as the N64's compiler and as the PC's see it. The tool works out the
   structs' layouts itself.
2. Every function becomes constraints about addresses: where they are made, and how assignments, arguments, results,
   fields and struct copies move them. Solved for the whole program, they give the objects and offsets that each read
   or write can reach. The ROM's tables of addresses and of functions take part.
3. Both views name a place by its N64 offset, so that a disagreement on the PC does not blur which field is meant. What
   an access reaches on the PC is read from the PC's view alone.
4. Each read, write, step to another row and address of a field in the N64's view is paired with the same one in the
   PC's, and the PC's offset, width and row size are judged by the record's rule. Code that only the PC has is judged
   by itself.
5. For class f, every use in the PC's view is put at its place in its object: the rows of an array of records are laid
   on one another, and the steps of indexes and loops give the elements of smaller arrays. Where two uses share bytes
   and differ in width or start, the rarer width is reported.

The summary says how many uses of memory were followed to an object, and names the files with uses that were not, the
files with compile errors, and the variables that name places inside records.

### What this check cannot see

- Arithmetic: a right field with a wrong value.
- Whether the port turns the ROM's data around in the width that the files read. Class f only proves that the files
  agree on one; `READ_BE16` on data that the port has turned already, where no file reads it plainly, is not seen
  either.
- Two widths in an array whose steps have no known end: the tool then takes every element up to the next variable, so it
  reports more than there is, and the allow file holds those places. What code outside the set does is not seen.
- The order of the code. It knows where an address can go, not when, so a field that holds an address on one path and a
  number on another counts as holding an address.
- Who spoils a handle field: while one file still stores whole addresses there, a 4-byte read of the field in another
  file is not reported. The file that stores them is.
- How far a loop runs, unless its count is a constant. An overrun with a computed count, or in a block whose size is
  computed, is not found.
- Records inside resources, and what the code outside the set (the SDK, libmus) does with the addresses it gets.
- Different elements of an array: all rows of one array count as one object.
- Whether the port's own definitions are large enough and in the right place: the two lists above are to be checked
  against them.

### The self-test of port_layouts.py

`--self-test` copies the sources to a temporary folder. The unchanged copy must give the same findings as the
decompilation. Then each control plants one mistake in the copy, at least one for each class, and the finding must
appear; six controls also hold the right form of the code, in which nothing may be found. Three controls change a line
of an existing file. When such a line is gone, the self-test fails and names the control to correct.

## The game's variables: tools/port_data.py

The game files declare the game's variables and do not define them: on the N64 the linker finds them in the ROM's data
and in zeroed memory. The PC port defines them in C that it makes when it configures, and fills them from the player's
ROM when it starts, and overlay 4's again each time the game loads that overlay.
[`port/game_vars.tsv`](../port/game_vars.tsv) says how. It holds names, addresses, sizes, widths and counts, and no
value from the ROM. [`tools/port_data.py`](../tools/port_data.py) writes it:

```
python3 tools/port_data.py --jobs 2                      # write port/game_vars.tsv
python3 tools/port_data.py --jobs 2 --check              # compare instead: exit status 1 when the file is out of date
python3 tools/port_data.py --jobs 2 --verify             # also look at the values in the ROM and print hints
python3 tools/port_data.py --jobs 2 --explain D_8014521C # a variable's size, declarations and every use
python3 tools/port_data.py --jobs 2 --self-test          # the tool's own check, on a copy
```

Run it after a change to a game file's declaration or use of a variable, to the PC types in `include/`, or to
`tools/port_tables.py`, and commit the new table with the change. It needs clang, Python 3.8 or later with only its
standard library, `baserom.z64` and the data that the first run of `build.py` extracts. A run takes about 90 seconds
with two jobs, the self-test about four minutes. The exit status is 0 when the table is written or up to date, 1 for
`--check` when it is not and for `--self-test` when a control failed, and 2 when the tool cannot write a right table;
it then lists every problem. `--output` and `--tables` name other files, for trying something.

Each object is one variable of its whole size (see "Names inside other objects" [above](#what-porth-provides)), so the
table has one row for each, and no two overlap.

### The columns

Numbers are hexadecimal, without `0x`. Comment lines start with `#`; those with `section` give each section's name,
first address, end and ROM offset (`-`: it starts as zero).

| Column | Meaning |
| :-- | :-- |
| name | The C name. `D_XXXXXXXX`: a variable that game files use. `rom_XXXXXXXX`: data that no game file names, only an address in one of the ROM's tables; in overlay 3's or 5's data with the overlay's mark (`rom_8014BEC8_ovl3`), since those overlays share their addresses with overlays 2 and 4. |
| address | The N64 address of its first byte. It is the name's number, except for `D_80143CE6` and `D_80143D32`. |
| section | `main.data` or `ovl4.data` (filled from the ROM), `main.bss` or `ovl4.bss` (start as zero), `code`, or `other` (the port defines it by hand). |
| n64_bytes, pc_bytes | Its size on the two machines. |
| align | The alignment it needs on the PC: 16 bytes for an object of 16 bytes or more, because compilers expect that of arrays. |
| kind | `zero`: starts as zero. `data`: values. `raw`: data that stays in the N64's byte order, such as a palette. `table`: holds addresses. `gfx`: a display list. `func`: not an object, but a function that a table names (its C name is in the layout column). `port`: defined by the port. |
| layout | How the bytes are turned (below), or `-`. |
| pc_type | The type that `port_decls.h` or a file gives an object with addresses, for reading; otherwise `-`. |

A layout is one or more parts, separated by `;`, which follow one another and fill the object on both machines. A part
is `count:n64_row:pc_row:fields`: so many rows, their size on the N64 and on the PC, and the fields of one row as
`n64_offset.pc_offset.code`, separated by commas. The codes:

| Code | On the N64 | On the PC |
| :-- | :-- | :-- |
| `1`, `2`, `4`, `8` | a value of that many bytes, big-endian | the same value in the PC's byte order |
| `p` | the address of data, or 0 | a pointer, or NULL |
| `f` | the address of a function, or 0 | a pointer to the function |
| `h` | the address of data, or 0, in a record that keeps the N64's layout | a 4-byte handle ([port.h](#what-porth-provides)) |
| `n` | a number or an address | a number as wide as a pointer |
| `g` | a display-list command of 8 bytes | `port.h`'s `Gfx` of 16 |

So `3e:1:1:0.0.1;2d:2:2:0.0.2` is 62 bytes and then 45 values of 16 bits, and `f:4:8:0.0.p` is 15 pointers. A `zero`
row has a layout only when it holds addresses, so that an address inside the object can be turned into a PC pointer.

### How the tool works it out

1. **The names** are those that the PC text of the files in `tools/port_filelist.py --set match` uses and none of them
   defines. An address comes from the name or from `build.json`.
2. **The size** is the largest that a file declares. When a file declares an array without a size, when the code steps
   on from a single value, reads behind it or gives its address to another file or to Nintendo's code, the object goes
   on to the next variable, to data that an address in the ROM's tables names, or to a switch's jump table. (A name
   that only other files use is no end: some stand for a place inside an object, and an object that ends too early
   makes the PC read another variable. So some objects have more bytes than they need.) What the code reaches must lie
   inside. `SIZES` in the tool holds the exceptions, each with its reason.
3. **The widths** come from what the code reads, as `tools/port_layouts.py` follows it through casts, pointers and
   calls: a table that every file declares as bytes and that the code reads as 16-bit values holds 16-bit values. A
   struct that the code copies as a whole counts as a read of its fields. A declared type decides where it fits all
   reads. When reads of one width step through the object, every step must find that width. `LAYOUTS` holds the
   objects whose reads leave a choice, each with its reason.
4. **Addresses** are described by hand in [`tools/port_tables.py`](../tools/port_tables.py), with the words that
   [`tools/port_shapes.py`](../tools/port_shapes.py) explains. The tool follows every address of a table in the ROM
   and gives the data behind it a row, or finds the row it lies in; the code's reads must agree with the description.

It stops when a read or a declaration goes past its object, when two reads need the same bytes at two widths, when a
name has no address or no size, when two objects overlap, when an object with addresses has no description, when a
description names an address that leads nowhere or a function that the port does not compile, and when two
descriptions disagree.

`--verify` prints hints, not errors: floats that are no usual numbers, 16-bit and 32-bit values that would be much
smaller with their bytes turned round, bytes that look like 16-bit values, and values that look like addresses. It
also lists the data that lies in no object: jump tables, constants that the C writes as literals, and data of code
that the port does not compile. The hints today: `D_80056470` is a NaN on purpose, and five tables of flag bits look
swapped.

The self-test changes a copy of the sources, the descriptions or the ROM's bytes in memory, one mistake at a time, and
each must stop the tool with the right message, or change the row as it should.

### What this check cannot see

- A read whose object the solver does not know (`tools/port_layouts.py` counts those), or data that code outside the
  set (the SDK) reads. An object without any read takes its declared type.
- An index that runs past a declared size or below 0, unless its range is a constant. The N64 then reads the variable
  that its linker put next to the table, and the PC another one.
- A name that stands for an address before its table (see "Names inside other objects" [above](#what-porth-provides))
  in a file without a macro for it. The tool takes the name for an object of its own, so on the PC the code reads
  another variable, and the object in front of the name ends there, although its own table may go on. A sign of one is
  a variable whose first bytes no file reads, with numbers of another kind in them. A run beside the ROM's own
  instructions finds it when it reaches the code.
- Whether a description's record has the right fields where the code reads none of them.
- Two files that use the same bytes of zeroed memory at two widths. The table has no widths for such memory.
