#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

void *func_800DD740_ovl1(s32);
void func_801158A8_ovl3(Gfx **, void *, s32, s32, s32, s32);
extern s16 D_80148BD8[]; /* x, y pairs */

/* func_801168C4_ovl3 - name: drawResultMark(gfx, code, spot, y)
 *
 * Draws the text of character code + 0xF1C6 at spot of D_80148BD8 (x, y pairs) moved down by y, 24 pixels wide.
 */
void func_801168C4_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Gfx *dl = *arg0;

    func_801158A8_ovl3(&dl, func_800DD740_ovl1(arg1 + 0xF1C6), D_80148BD8[arg2 * 2], arg3 + D_80148BD8[arg2 * 2 + 1], 0x18, 0);
    *arg0 = dl;
}
