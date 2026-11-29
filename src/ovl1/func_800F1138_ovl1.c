#include "common.h"

s32 func_80007F94(s32, u8 *);
u8 *func_800096D0(s32, s32, s32);
extern u8 D_80103804[];

void func_800F1138_ovl1(s32 arg0, s32 arg1) {
    *func_800096D0(func_80007F94(arg0, D_80103804), arg1, 0) = 0;
}
