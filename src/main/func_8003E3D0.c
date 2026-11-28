#include "common.h"

s32 func_8003E2D0();
s32 func_80034AE0();
s32 func_8003FBE0();

char *strchr(char *p, char c);

s32 func_8003E340(s32 a0, s32 a1, s32 a2, s32 a3);

s32 func_8003E3D0(u32 a, s32 *out) {
    if (func_8003FBE0() != 0) return -1;
    *out = *(vs32 *)(a | 0xA0000000);
    return 0;
}

