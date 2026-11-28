#include "common.h"

extern double D_80055F28;
extern double D_80055F30;

typedef struct { u8 p0[0x20]; float f20; u8 p1[0x92]; u8 b6; u8 p2[0x1E]; volatile u8 d5; u8 p3[6]; float fdc; } S;

u8 *func_8002A000(S *a, u8 *p) {
    double x, y;
    a->b6 = *p++;
    a->d5 = *p++;
    x = D_80055F28 / (float)a->d5;
    y = -(float)*p / D_80055F30;
    a->fdc = x;
    a->f20 = y;
    return p + 1;
}
