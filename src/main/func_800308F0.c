#include "common.h"

typedef struct { s16 h[20]; s32 pad28; s32 f2C; } Sp;
extern f64 D_80056120;

void func_800308F0(Sp *d) {
    s32 i;
    s16 half;
    f64 r, p;
    d->f2C = 1;
    half = (d->h[0] << 15) >> 16;
    d->h[1] = 0x4000 - half;
    for (i = 7; i >= 0; i--) d->h[i + 4] = 0;
    p = half / D_80056120;
    d->h[12] = half;
    r = p;
    for (i = 9; i < 16; i++) {
        p *= r;
        d->h[i + 4] = (s16)(p * D_80056120);
    }
}
