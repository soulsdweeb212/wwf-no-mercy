#include "common.h"

s32 func_800DD328_ovl1(s32, s32);
s32 func_800DD490_ovl1(s32);
s32 func_800DD520_ovl1(s32);

s32 func_800DD5A4_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 r;

    if (!(arg0 & 0xF0000000)) {
        arg0 |= 0x10000000;
    }
    if (arg4 & 0x8000) {
        r = func_800DD520_ovl1(arg0);
    } else {
        r = func_800DD490_ovl1(arg0);
    }
    if (r != 0) {
        return func_800DD328_ovl1(r, arg4);
    }
    return 0;
}
