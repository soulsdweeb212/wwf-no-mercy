#include "common.h"

extern u16 D_8014816A[][2];
void func_80122B40_ovl3(s32 *, s32, s32, s32, s32);

void func_80122BA4_ovl3(s32 *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    s32 g;

    g = *arg0;
    func_80122B40_ovl3(&g, arg1, arg2, D_8014816A[arg3][0], arg4);
    *arg0 = g;
}
