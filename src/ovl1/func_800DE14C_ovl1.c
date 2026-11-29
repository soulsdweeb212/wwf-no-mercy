#include "common.h"

void func_800DDFA4_ovl1(s32 *, s32, s32, s32, s32);

void func_800DE14C_ovl1(s32 *arg0, s32 arg1) {
    s32 g = *arg0;

    if (arg1 < -0xFF) {
        s32 c = -arg1 - 0x100;

        func_800DDFA4_ovl1(&g, c, c, c, 0xFF);
    } else if (arg1 < 0) {
        func_800DDFA4_ovl1(&g, 0, 0, 0, -arg1);
    } else {
        func_800DDFA4_ovl1(&g, 0xFF, 0xFF, 0xFF, arg1);
    }
    *arg0 = g;
}
