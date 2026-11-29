# WWF No Mercy (decompilation)

A matching decompilation of WWF No Mercy for the Nintendo 64, started with [decompdecomp](https://github.com/n-delic/decompdecomp).
1599 of 3468 functions are C that compiles to exactly the original code (33.5% of the code by size); the rest are still assembly.
`build.py` rebuilds the game from this tree and checks it against your original, byte for byte.

## Build

1. Put your own copy of the game here as `baserom.z64` (it is in `.gitignore`; never commit it). The tree matches the copy
   with SHA-1 `91cee3d096f4a76644d8b35b9aead6448909abd1`.
2. `python3 build.py`. It uses decompdecomp's pinned period compiler (KMC GCC 2.7.2), its binutils and its Python
   packages (`decompnet`), so decompdecomp must be installed. The system `python3` does not have those packages, so
   `build.py` re-runs itself under decompdecomp's own Python. It finds that Python from the `decomp` command (the first
   line of `~/.local/bin/decomp`, or the `python` it launches) and, if `decomp` isn't on `PATH`, from the
   `uv tool install` location `~/.local/share/uv/tools/decompnet/bin/python`. If neither exists it stops with "install
   decompdecomp first".

If `build.py` can't find decompdecomp's Python, run it with that interpreter directly, for example
`~/.local/share/uv/tools/decompnet/bin/python build.py`.

## The game's parts

The game is a main program plus five overlays: blocks of code and data that it loads from the cartridge when it needs
them. Its own table of them is at ROM offset 0x539A0. Overlays share memory, so two functions in different overlays
can have the same address:

| Part | ROM | Loads at | Functions |
| :-- | :-- | :-- | --: |
| main | 0x001060-0x057270 | 0x80000460 | 966 |
| overlay 1 | 0x057310-0x081210 | 0x800D9960 | 404 |
| overlay 2 | 0x081210-0x0AE390 | 0x80106760 | 214 |
| overlay 3 | 0x0AE390-0x0FD250 | 0x80106760 | 657 |
| overlay 5 | 0x0FD250-0x144BE0 | 0x80106760 | 327 |
| overlay 4 | 0x144BE0-0x1BD150 | 0x800D9960 | 900 |

Overlay 1 is loaded together with overlay 2, 3 or 5; overlay 4 is large and takes the place of both. A function in
main or overlay 4 is named `func_<address>`. In the other overlays the name ends in `_ovl<N>`
(`func_80112920_ovl3`), so that no two functions share a name. Each overlay's data is still kept as one binary block.

`splat.yaml` holds this map. After changing it, run `python3 tools/make_map.py` (with decompdecomp's Python, as for
`build.py`): it runs splat and rewrites the overlay lines of `symbol_addrs.txt`, `build.json` and `objdiff.json`.
Then `python3 build.py` must say *identical* again.

`python3 tools/check_rodata.py`, run after a build, checks what *identical* cannot: the jump tables and constants
that the compiler makes for a C function. It must report 0 not found. When it lists a function, its `switch` sends
some value to the wrong body: `python3 tools/relabel_switch.py NAME` renumbers the cases from the game's own table.

## Layout

| Path | What it is |
| :-- | :-- |
| `src/<part>/<function>.c` (`main`, `ovl1` to `ovl5`) | Decompiled functions, one per file, each matching the original. |
| `asm/nonmatchings/` | Assembly of every function (the target for the decompiled ones). |
| `asm/data/`, `asm/*.s`, `assets/` | Data, start-up code and binary parts, still as assembly or binary. |
| `include/common.h` | Types, structs and prototypes worked out so far. |
| `game.ld` | Places every function and data block at its original address. |
| `build.json`, `build.py` | How each file is built, and the build. |
| `objdiff.json` | Per-function units for [objdiff](https://github.com/encounter/objdiff) (`python3 build.py targets` makes their targets). |

Keep going with any tool: write a function in C under `src/`, add it to `build.json` (see the existing entries),
run `build.py`. When it says *identical*, the function matches. This is the base for ports and mods: once
everything is C, the game can be rebuilt, changed and moved to other platforms.

The game's code and data belong to their rights holder: keep this tree to yourself unless you have the right to
share it.

## Notes
- `func_8002BA50`: kept as assembly, its own data isn't laid out like the game's
- `func_8002D550`: kept as assembly, its own data isn't laid out like the game's
- `func_80030994`: kept as assembly, its own data isn't laid out like the game's
- `func_800331B8`: kept as assembly, its own data isn't laid out like the game's
- `func_800F1EA4`: kept as assembly, its own data isn't laid out like the game's
- `func_80102C4C`: kept as assembly, its own data isn't laid out like the game's
- `func_80120D98`: kept as assembly. Its C gives the same code only while its switch sends the wrong case values to
  the bodies; with the game's own case values the compiler picks other registers.
- A source file can hold several functions that follow one another: give each the same `"c"` in `build.json`, and the
  object is placed once, at the first function's address. `src/ovl4/func_8012ECD4.c` also holds `func_8012ED0C`:
  compiled apart, the assembler pads the first `mul.s` of `func_8012ED0C` with a `nop` the game does not have.
