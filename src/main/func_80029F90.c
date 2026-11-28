#include "common.h"

extern double D_80055F18;
extern double D_80055F20;
extern double D_80055F28;
extern double D_80055F30;

typedef struct { u8 p0[0x20]; float f20; u8 p1[0x8E]; s16 h_b2; s16 h_b4; u8 b6; u8 p2[0x1E]; u8 d5; u8 p3[6]; float fdc; } S;

u8 *func_80029F58(S *a, u8 *p) {
    a->h_b2 = 0;
    a->h_b4 = *p++;
    return p;
}

u8 *func_80029F6C(S *a, u8 *p) {
    int hi = *p++;
    a->h_b4 = 0;
    a->h_b2 = (hi << 8) | *p++;
    return p;
}

u8 *func_80029F90(S *a, u8 *p) {
    a->b6 = *p++;
    a->d5 = *p++;
    a->f20 = (float)*p / D_80055F18;
    a->fdc = D_80055F20 / (float)a->d5;
    return p + 1;
}

u8 *func_8002A000(S *a, u8 *p) {
    a->b6 = *p++;
    a->d5 = *p++;
    a->fdc = D_80055F28 / (float)a->d5;
    a->f20 = -(float)*p / D_80055F30;
    return p + 1;
}
