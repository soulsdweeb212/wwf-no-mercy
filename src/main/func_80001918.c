/* func_80001918: sets one of the four tint colours of the display list being built. Suggested name:
 * setTintSlot(check, slot, rgba).
 *
 *     if (slot < 4 && check < 2)
 *         for k in 0..3: func_800018E0(&D_80062B68[D_80043610][slot][k], &D_80062B88[D_80043610][slot][k], rgba[k]);
 *
 * D_80062B68 holds primitive colours and D_80062B88 environment colours, [2][4][4] bytes each: one table for each of
 * the two display-list buffers (D_80043610, the buffer index that func_80002DE4 flips after every task), four slots,
 * R G B A. func_800028B4 writes slot (owner's colour & 0xF) of the current table as G_SETPRIMCOLOR and G_SETENVCOLOR
 * before it calls a mesh's list. Each byte of rgba is a tint channel (func_800018E0: 0x80 leaves the colour alone).
 * The first parameter is only range-checked, never used as an index. func_80001A04 calls this for check 0 and 1 and
 * every slot with {0x80, 0x80, 0x80, 0xFF}, which looks meant to reset both tables (inferred), but both calls write
 * the table that D_80043610 picks. The other caller is func_80001A78. */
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
