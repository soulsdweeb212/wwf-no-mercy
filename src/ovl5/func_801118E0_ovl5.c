#include "common.h"

s8 func_8000AB9C(s32, s32);

s32 func_801118E0_ovl5(s32 arg0, s32 arg1) {
    s32 v = func_8000AB9C(arg0, arg1);

    if ((u32)v >= 100) {
        v = 0;
    }
    return v;
}
