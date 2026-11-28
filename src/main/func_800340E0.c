#include "common.h"

typedef struct { s32 pad0; s32 (*f4)(void *, s32); } Vt;
typedef struct { Vt *vt; char pad[0x10]; s32 f14; } Obj2;
typedef struct { char pad[4]; char f4[0x10]; void *f14; } Node;
void func_80033B1C(void *);
void func_80033AFC(void *, void *);

void func_800340E0(Node *n) {
    void *c;
    while ((c = n->f14) != NULL) {
        func_80033B1C(c);
        func_80033AFC(c, n->f4);
    }
}

typedef struct { s32 w0; s32 w1; } Gfx;

Gfx *func_800339D0(Obj2 *o, s32 a1, s32 a2, s32 a3, s32 a4) {
    Gfx *g = (Gfx *)o->vt->f4(o->vt, a4);
    g[0].w0 = 0x08000000;
    g[0].w1 = (a2 * 2) & 0xFFFF;
    g[1].w0 = 0x0D000000;
    g[1].w1 = 0x04400580;
    g[2].w0 = 0x08000000;
    g[2].w1 = (a2 * 4) & 0xFFFF;
    g[3].w0 = 0x06000000;
    g[3].w1 = o->f14;
    return g + 4;
}

typedef struct { s16 h[20]; s32 pad28; s32 f2C; } Sp;

void func_800308F0(Sp *d) {
    s32 i;
    s32 half;
    f64 r, p;
    d->f2C = 1;
    half = d->h[0] >> 1;
    d->h[1] = 0x4000 - half;
    for (i = 7; i >= 0; i--) d->h[i + 4] = 0;
    r = (s16)half / 16384.0;
    d->h[12] = half;
    p = r;
    for (i = 9; i < 16; i++) {
        p *= r;
        d->h[i + 4] = (s16)(p * 16384.0);
    }
}
