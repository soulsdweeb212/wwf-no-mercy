#include "common.h"

extern s16 D_800845F2[];
extern s16 D_800845F0[];
extern u8 D_80085D21[];
extern u8 D_80085D22[];
extern u8 D_80085D23[];
extern u8 D_8009FF78[];
extern u8 D_80052CC4[];
extern u8 D_80052CCC[];
extern u8 D_80052CD4[];

typedef struct {
    s16 f0;
    s16 f2;
    s32 f4;
    f32 f8;
    f32 fC;
    s32 pad10[1];
    f32 f14;
    f32 f18;
    s32 pad1C;
    f32 f20;
    f32 f24;
} S220D0;

void func_8002240C(s16 a, s16 b, s16 c, s16 d) {
    s32 off = d * 4 + c * 12;
    *(s16 *)((u8 *)D_800845F0 + off) = a;
    *(s16 *)((u8 *)D_800845F2 + off) = b;
}

void func_800220D0(S220D0 *p, s16 a, s16 b, s32 c, f32 x, f32 y) {
    f32 t;
    p->f4 = c;
    p->f14 = y;
    p->f18 = x;
    p->f8 = y * 0.5;
    p->fC = x * 0.5;
    if (b != 0) {
        t = 1.0 / b;
        p->f20 = (p->f14 - p->f8) * t;
        p->f24 = (p->f18 - p->fC) * t;
    } else {
        p->f20 = 0.0f;
        p->f24 = 0.0f;
    }
    p->f0 = a;
    p->f2 = b;
}

void func_8002360C(s16 a, u8 b) {
    D_80085D21[a * 0x608] = b;
    D_80085D22[a * 0x608] = 0;
    D_80085D23[a * 0x608] = 0;
    D_8009FF78[a] = b;
}

s32 func_80023A20(s16 a) {
    u32 i = D_80085D21[a * 0x608];
    u32 r, g, b;
    if (i == 6) {
        i = 5;
    }
    r = D_80052CC4[i] >> 1;
    if (r != 0) r += 0x40;
    g = D_80052CCC[i] >> 1;
    if (g != 0) g += 0x40;
    b = D_80052CD4[i] >> 1;
    if (b != 0) b += 0x40;
    return ((r & 0xF8) << 8) | 1 | ((g & 0xF8) << 3) | ((b & 0xF8) >> 2);
}
