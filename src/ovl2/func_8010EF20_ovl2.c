#include "common.h"

s32 func_800DF040_ovl1(s32, s32);

s32 func_8010EF20_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 r = func_800DF040_ovl1(arg1, arg2);

    if (r < 0) {
        return arg0;
    }
    return r;
}
