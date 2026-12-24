#include "common.h"

extern u16 D_80148494[];
void func_80122ABC_ovl3(s32 *, s32, s32, s32, s32, s32);

/* func_80122B40_ovl3 - name: drawTableCharInBox(gfx, part, box, index, frame)
 *
 * func_80122ABC_ovl3 with the character and the flags of row index of the pairs at D_80148494.
 *
 * Terms:
 *   index   a row of D_80148494, two u16 each: a special character and its flags.
 */
void func_80122B40_ovl3(s32 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 g;

    g = *arg0;
    func_80122ABC_ovl3(&g, arg1, arg2, D_80148494[arg3 * 2], D_80148494[arg3 * 2 + 1], arg4);
    *arg0 = g;
}
