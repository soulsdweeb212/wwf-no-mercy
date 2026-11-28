#include "common.h"

typedef struct { void *p0; u8 *p4; int i8; s16 sc; s16 se; } M;
int func_80009444(M *m, int x, int y, int f, int w) {
    u8 a0, t3, t0, t2;
    int r, v;
    if (y != 0) t2 = m->p4[x + (y - 1) * w]; else t2 = 0;
    if (y < m->se - 1) t0 = m->p4[x + (y + 1) * w]; else t0 = 0;
    if (x != 0) t3 = m->p4[y * w + x - 1]; else t3 = 0;
    if (x < w - 1) a0 = m->p4[y * w + x + 1]; else a0 = 0;
    r = 0;
    v = 0;
    if (!(f & 0xF0)) {
        if ((t2 & 0xF0) || (t0 & 0xF0) || (t3 & 0xF) || (f & 0xF)) v = 0x10;
    }
    if (!(f & 0xF)) {
        if ((t2 & 0xF) || (t0 & 0xF) || (f & 0xF0) || (a0 & 0xF0)) r = 1;
    }
    return r | v;
}
