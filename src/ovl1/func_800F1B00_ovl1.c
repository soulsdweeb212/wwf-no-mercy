#include "common.h"

void func_800F13C4_ovl1(s32 *, s32, s32, s32, s32);

void func_800F1B00_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    s32 pad[8];
    s32 g = *arg0;
    s32 u = (arg3 & 0xF0) * 2 + 0x10;
    s32 v = ((arg3 << 5) & 0x1E0) + 0x10;

    func_800F13C4_ovl1(&g, arg1 - (arg4[0] - 1) * 16 + u, arg1 - (arg4[1] - 1) * 16 + v, arg2, arg2 + 0x10);
    *arg0 = g;
}
