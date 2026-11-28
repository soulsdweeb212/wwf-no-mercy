#include "common.h"

extern double D_80055F28;
extern double D_80055F30;

typedef struct { u8 p0[0x20]; float f20; u8 p1[0x8E]; s16 h_b2; s16 h_b4; u8 b6; u8 p2[0x1E]; u8 d5; u8 p3[6]; float fdc; } S;

u8 *func_80029F58(S *a, u8 *p);

u8 *func_80029F6C(S *a, u8 *p) {
    int hi = *p++;
    s16 v = (hi << 8) | *p++;
    a->h_b4 = 0;
    a->h_b2 = v;
    return p;
}

