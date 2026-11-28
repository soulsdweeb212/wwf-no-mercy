#include "common.h"

typedef struct { s32 a; s32 b; } P2;
extern P2 *D_80053124[];
extern s32 D_80053120;
extern u8 *D_800A9958;
s32 func_8002AA90();
s32 func_800331A4();
s32 func_8002B12C();
s32 func_80034AE0();

s32 func_8002AD88(void) {
    P2 **p;
    s32 m = 0;
    s32 v;
    if (*D_80053124 != 0) {
        for (p = D_80053124; *p != 0; p++) {
            v = (*p)->a;
            if (m < v) m = v;
        }
    }
    return m;
}

s32 func_8002AE10(s32 i) {
    u8 *r;
    s32 ret = 1;
    if (i < D_80053120) {
        func_8002AA90(D_80053124[i]);
        r = *(u8 **)(D_800A9958 + 0x34);
        func_800331A4(*(s32 *)(r + 0x20), 1, r);
        ret = 0;
    }
    return ret;
}

void func_8002B0C0(u32 a) {
    u8 *r = (u8 *)func_8002B12C();
    u32 x;
    if (r == 0) {
        x = a;
    } else {
        if ((a & 0xFF000000) == 0xFF000000) {
            a &= 0xFFFFFF;
            a += 0x140000;
        }
        x = *(u32 *)(r + 0x10);
        x += a;
        x -= *(u32 *)(r + 0xC);
    }
    func_80034AE0(x, r);
}
