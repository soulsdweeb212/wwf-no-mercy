#include "common.h"

extern f64 D_80055C30;
extern f64 D_80055C38;
extern s16 D_80070D02[];
extern s8 D_8006A228[2][4][8];
extern u8 D_80069F22;
extern s32 D_80069F28;
extern u8 D_800A11AC[];
void func_8002240C(s16, s32, s32, s32);
s32 func_800135D0(s32, void *, void *);
void func_80013E40(s16 a, s16 b);

f32 func_80013F00(s16 i) {
    f32 t = D_80070D02[i] * D_80055C30;
    return t + D_80055C38;
}

void func_80013EB0(s16 a) {
    u32 i;
    for (i = 0; i < 8; i++) {
        func_80013E40(a, i);
    }
}

void func_80013E40(s16 a, s16 b) {
    s8 *p = &D_8006A228[0][a][b];
    if (*p >= 0) {
        func_8002240C(a, 0, D_8006A228[1][a][b], *p);
        *p = -1;
    }
}

void func_80013234(s16 a) {
    u32 i;
    u8 *p = D_800A11AC;
    s32 v = *(s32 *)((u8 *)&D_80069F28 + a * 0xC0 + *((u8 *)&D_80069F22 + a * 0xC0) * 4);
    for (i = 1; i < 0x14; i++) {
        u8 *q = p + a * 0xB24;
        v = func_800135D0(v, q, q + 0xC);
        p += 0x7C;
    }
}
