#include "common.h"

extern u8 D_80067C60[];
void *func_80008110(s32, s32);
void bzero(void *, s32);

void func_80008214(u8 *p) {
    *(s32 *)(p + 0x50) = 0;
    *(s32 *)(p + 0x54) = 0;
    *p = 0xFF;
}

s32 func_80008228(u8 *p, s32 unused) {
    u8 *q = D_80067C60;
    s32 i = 0;
    do {
        if (p[1] == q[1] && p[0] == q[0]) return i;
        q += 2;
        i += 2;
    } while (q[0] != 0);
    return -1;
}

u8 *func_80008274(u8 *p) {
    s32 i = func_80008228(p, 0);
    if (i < 0) return 0;
    return D_80067C60 + i;
}

u8 *func_80008184(s32 a, s32 b) {
    u8 *r;
    if (a == 0 || b == 0) return 0;
    r = func_80008110(a, b);
    if (r == 0) return 0;
    if (*(s32 *)(r + 0x50) == 0) {
        *(s32 *)(r + 0x50) = a;
        *(s32 *)(r + 0x54) = b;
        bzero(r, 0x50);
        *r = 0xFF;
    }
    return r;
}
