#include "common.h"

s32 func_8003E2D0();
s32 func_80034AE0();
s32 func_8003FBE0();

char *strchr(char *p, char c) {
    while (*p != c) {
        if (*p++ == 0) return 0;
    }
    return p;
}

s32 func_8003E340(s32 a0, s32 a1, s32 a2, s32 a3) {
    if (func_8003E2D0() != 0) return -1;
    *(vs32 *)0xA4040000 = a1;
    *(vs32 *)0xA4040004 = func_80034AE0(a2);
    if (a0 == 0) {
        *(vs32 *)0xA404000C = a3 - 1;
    } else {
        *(vs32 *)0xA4040008 = a3 - 1;
    }
    return 0;
}

s32 func_8003E3D0(u32 a, s32 *out) {
    if (func_8003FBE0() != 0) return -1;
    *out = *(vs32 *)(a | 0xA0000000);
    return 0;
}

s32 func_8003E420(u32 a, s32 v) {
    if (func_8003FBE0() != 0) return -1;
    *(vs32 *)(a | 0xA0000000) = v;
    return 0;
}
