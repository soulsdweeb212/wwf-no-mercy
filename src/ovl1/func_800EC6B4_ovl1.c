#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800ECC00_ovl1 */
s32 func_800ECC00_ovl1(u16);
#endif
#ifdef TARGET_PC
/* PC: D_80097ED4 is the field +0x14 of the run record D_80097EC0 (port_decls.h, RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097ED4 D_80097EC0.unk14
#else
extern u16 D_80097ED4;
#endif
extern u8 D_801059F0;
extern s16 D_80105B58;
extern s16 D_80106144;
extern u8 D_80106374[];

/* func_800EC6B4_ovl1 - name: scrollGridToCursor()
 *
 * Sets the scroll of the grid of rows (D_80105B58 across, D_80106144 down) so that the cell of D_80097ED4
 * (func_800ECC00_ovl1: row in the high nibble, column in the low) stays in view.
 */
void func_800EC6B4_ovl1(void) {
    s32 v = func_800ECC00_ovl1(D_80097ED4);
    s32 row = v >> 4;
    s32 col = v & 0xF;
    u8 n = D_80106374[row];
    s32 x = 0;
    s32 y;
    s32 lim;

    if (n >= 6) {
        s32 w = col * 2 + 1;

        x = (w - n) * 16;
        lim = (n - 6) * 16;
        if (x < -lim) {
            x = -lim;
        }
        if (x > lim) {
            x = lim;
        }
    }
    y = (row << 5) - 0x40;
    if (y < 0) {
        y = 0;
    }
    lim = (D_801059F0 << 5) - 0x90;
    if (y > lim) {
        y = lim;
    }
    D_80105B58 = x;
    D_80106144 = y;
}
