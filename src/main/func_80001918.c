/* func_80001918 - name: setTintSlot(check, slot, rgba)
 *
 * Sets one of four tint colours. (A tint is a colour the game mixes onto a mesh, for example to flash a wrestler.)
 * Each byte of rgba is a channel; 0x80 leaves the colour as it is (func_800018E0).
 *
 *     if (slot < 4 && check < 2)
 *         for k in 0..3: func_800018E0(&D_80062B68[D_80043610][slot][k], &D_80062B88[D_80043610][slot][k], rgba[k]);
 *
 * D_80062B68 holds primitive colours and D_80062B88 environment colours (two colour inputs of the combiner), [2][4][4]
 * bytes each: one table for each of the two display-list buffers (D_80043610, which func_80002DE4 flips after every
 * task), four slots, R G B A. func_800028B4 sends the current table's slot (owner's colour & 0xF) before a mesh.
 *
 * A slip in the game: check is only range-checked, never used as an index. func_80001A04 calls this for check 0 and 1
 * and every slot with {0x80, 0x80, 0x80, 0xFF}, apparently to reset both tables, but both calls write the current
 * one. So table 1 stays zero until a tint is set while buffer 1 is current: in Project64 every second task has
 * primitive and environment colour 0 instead of 000000FE and FFFFFFFF. It is not visible, because the combiners used
 * without a tint do not read them (inferred from the pictures). Other caller: func_80001A78.
 *
 * Why a second match draws differently from the first (measured on the PC, the game's own code): at the match's start
 * func_800E1980 calls func_8000E70C, which sets the four slots of the *current* table to {0x80, 0x80, 0x80, 0xFF}.
 * The first match after boot starts on buffer 0, so table 1 stays zero for the whole match; the next one starts on
 * buffer 1 (D_80043610 at its start), so both tables then hold the same colours. The second match therefore differs
 * from the first in every frame's drawing, though not in the game. On the natural route the menus may already have set
 * table 1, so the first real match may draw like the second one here (inferred). */
#include "common.h"

extern s16 D_80043610;
extern u8 D_80062B68[][4][4];
extern u8 D_80062B88[][4][4];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800018E0 */
void func_800018E0(u8 *, u8 *, u8);
#endif

void func_80001918(u8 a, u8 b, u8 *c) {
    if (b < 4 && a < 2) {
        func_800018E0(&D_80062B68[D_80043610][b][0], &D_80062B88[D_80043610][b][0], c[0]);
        func_800018E0(&D_80062B68[D_80043610][b][1], &D_80062B88[D_80043610][b][1], c[1]);
        func_800018E0(&D_80062B68[D_80043610][b][2], &D_80062B88[D_80043610][b][2], c[2]);
        func_800018E0(&D_80062B68[D_80043610][b][3], &D_80062B88[D_80043610][b][3], c[3]);
    }
}
