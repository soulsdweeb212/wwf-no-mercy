#include "common.h"

extern s32 D_80090B90;

s32 func_8003D640(s32 a) {
    if (D_80090B90 != 0) {
        return a << 7;
    }
    return a << 6;
}

