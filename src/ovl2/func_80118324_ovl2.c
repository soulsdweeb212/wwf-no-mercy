#include "common.h"

s32 func_801182BC_ovl2(s32);
extern s32 D_801311F0[];
extern s32 D_8015C8D8;

void func_80118324_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    if ((arg1 >= 0) && (D_8015C8D8 < (D_801311F0[arg0] + arg2)) && (((D_8015C8D8 - arg2) * 2) < arg1)) {
        func_801182BC_ovl2(0x41F);
        D_8015C8D8 += 1;
    }
}
