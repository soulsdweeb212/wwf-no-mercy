# WWF No Mercy (decompilation)

A matching decompilation of WWF No Mercy for the Nintendo 64, started with [decompdecomp](https://github.com/n-delic/decompdecomp).
1361 of 1622 functions are C that compiles to exactly the original code; the rest are still assembly.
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

## Layout

| Path | What it is |
| :-- | :-- |
| `src/<segment>/<function>.c` | Decompiled functions, one per file, each matching the original. |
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
