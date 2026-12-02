#include "common.h"

s32 func_80003E90(s16);
s16 func_80003EA4(s16);
extern s16 D_80062FE6;
extern s16 D_80062FE8;

s16 func_80003F3C(void) {
    s16 ret;

    ret = func_80003EA4((s16) (func_80003E90(D_80062FE6) + 1));
    D_80062FE8 = ret;
    return ret;
}
