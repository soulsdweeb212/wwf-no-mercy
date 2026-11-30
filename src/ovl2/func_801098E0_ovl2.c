#include "common.h"

extern s32 D_800A957C;

s32 func_801098E0_ovl2(s32 arg0) {
    if (D_800A957C & 2) {
        return arg0 + 8;
    }
    if (D_800A957C & 1) {
        return arg0;
    }
    return arg0 + 4;
}
