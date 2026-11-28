#include "common.h"

typedef struct { s32 pad0; s32 (*f4)(void *, s32, s32, s32, s32); } Vt;
typedef struct { Vt *vt; char pad[0x10]; s32 f14; } Obj2;
typedef struct { s32 w0; s32 w1; } Gfx;

Gfx *func_800339D0(Obj2 *o, s32 a1, s32 a2, s32 a3, s32 a4) {
    Vt *vt = o->vt;
    Gfx *g = (Gfx *)vt->f4(vt, a1, a2, a3, a4);
    Gfx *p0 = g++;
    p0->w0 = 0x08000000;
    p0->w1 = (a2 * 2) & 0xFFFF;
    {
    Gfx *p1 = g++;
    p1->w0 = 0x0D000000;
    p1->w1 = 0x04400580;
    }
    {
    Gfx *p2 = g++;
    p2->w0 = 0x08000000;
    p2->w1 = (a2 * 4) & 0xFFFF;
    }
    g->w0 = 0x06000000;
    g->w1 = o->f14;
    return g + 1;
}
