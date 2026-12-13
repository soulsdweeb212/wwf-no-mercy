#include "common.h"

typedef struct { s32 f0; char p4[8]; s32 fC; s32 f10; s32 f14; char p18[0xC]; f32 f24; } In;
typedef struct { char p0[0x14]; In *f14; u8 f18; char p19[0xC3]; } A;
typedef struct { char p0[2]; s16 f2; u16 f4; char p6[0xA]; } Ent;
#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0; u32 w1; } Gfx;
#endif
typedef struct { char p0[2]; s8 f2; char p3[0x11]; Ent *f14; Gfx *f18; char p1c[0x18]; } B;
extern A D_800771D0[];
extern B D_80077C20[];
extern f32 D_80077E90[];
extern s32 D_80077EC0;
extern u16 D_80050860[];
extern char D_50878;
extern void func_80002268(void *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000C548 and func_8000C58C */
extern void func_8000C548(void *, void *, s32, f32, f32, f32);
extern void func_8000C58C(void *, void *, s32, s16, s32, s32, s32);
#endif
extern void func_8000CA18(void *, s16, s16);
void func_8001EB18(void) {
    u32 i;
    u32 j;
    A *base;
    B *bbase;
    f32 *fbase;
    Ent *e;
    Gfx *g;
    base = D_800771D0;
    bbase = D_80077C20;
    fbase = D_80077E90;
    D_80077EC0 = 1;
    for (i = 0; i < 12; i++) {
        func_8000C548(&base[i], &bbase[i], 5, 0.0f, 0.0f, 0.0f);
        func_8000C58C(&base[i], &bbase[i], 0, i + 0x7A7, 0, 0, 0);
        func_8000CA18(&bbase[i], D_80050860[i] + 1, D_80050860[i]);
        g = bbase[i].f18;
        { Gfx *_g = g++; _g->w0 = 0xE200001C; _g->w1 = 0x504240; }
        { Gfx *_g = g++; _g->w0 = 0xE3000A01; _g->w1 = 0; }
        { Gfx *_g = g++; _g->w0 = 0xDE000000; _g->w1 = (u32)&D_50878; }
        base[i].f14->f0 = 0;
        base[i].f14->f24 = -3000.0f;
        e = bbase[i].f14;
        fbase[i] = e->f2;
        for (j = 0; j < bbase[i].f2; j++) {
            e[j].f2 = e[j].f4;
            e[j].f4 = 0;
        }
        base[i].f18 = 0x80;
    }
    for (i = 0; i < 12; i++) {
        base[i].f14->fC = 0;
        base[i].f14->f10 = 0;
        base[i].f14->f14 = 0;
    }
    func_80002268(D_800771D0);
}
