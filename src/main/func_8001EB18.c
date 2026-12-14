#include "common.h"

#ifdef TARGET_PC
/* PC: the records are port.h's SceneNode, WorkBlock and ModelPart. */
typedef SceneNode A;
typedef ModelPart B;
#else
typedef struct { s32 f0; char p4[8]; s32 fC; s32 f10; s32 f14; char p18[0xC]; f32 f24; } In;
typedef struct { char p0[0x14]; In *f14; u8 f18; char p19[0xC3]; } A;
#endif
typedef struct { char p0[2]; s16 f2; u16 f4; char p6[0xA]; } Ent;
#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0; u32 w1; } Gfx;
#endif
#ifndef TARGET_PC /* on PC, B is port.h's ModelPart (above) */
typedef struct { char p0[2]; s8 f2; char p3[0x11]; Ent *f14; Gfx *f18; char p1c[0x18]; } B;
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800771D0 and D_80077C20 */
extern A D_800771D0[];
extern B D_80077C20[];
#endif
extern f32 D_80077E90[];
extern s32 D_80077EC0;
extern u16 D_80050860[];
#ifndef TARGET_PC /* on PC, the code uses port_decls.h's D_80050878, whose physical address D_50878 is */
extern char D_50878;
#endif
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
#ifdef TARGET_PC
        g = bbase[i].dl;
#else
        g = bbase[i].f18;
#endif
        { Gfx *_g = g++; _g->w0 = 0xE200001C; _g->w1 = 0x504240; }
        { Gfx *_g = g++; _g->w0 = 0xE3000A01; _g->w1 = 0; }
#ifdef TARGET_PC
        { Gfx *_g = g++; _g->w0 = 0xDE000000; _g->w1 = DL_ADDR(D_80050878); }
#else
        { Gfx *_g = g++; _g->w0 = 0xDE000000; _g->w1 = (u32)&D_50878; }
#endif
#ifdef TARGET_PC
        base[i].work->key = 0;
        base[i].work->unk24 = -3000.0f;
        e = bbase[i].vtx;
#else
        base[i].f14->f0 = 0;
        base[i].f14->f24 = -3000.0f;
        e = bbase[i].f14;
#endif
        fbase[i] = e->f2;
#ifdef TARGET_PC
        for (j = 0; j < (u32)bbase[i].vtxCount; j++) {
#else
        for (j = 0; j < bbase[i].f2; j++) {
#endif
            e[j].f2 = e[j].f4;
            e[j].f4 = 0;
        }
#ifdef TARGET_PC
        base[i].unk18 = 0x80;
#else
        base[i].f18 = 0x80;
#endif
    }
    for (i = 0; i < 12; i++) {
#ifdef TARGET_PC
        base[i].work->unkC[0] = 0;
        base[i].work->unkC[1] = 0;
        base[i].work->unkC[2] = 0;
#else
        base[i].f14->fC = 0;
        base[i].f14->f10 = 0;
        base[i].f14->f14 = 0;
#endif
    }
    func_80002268(D_800771D0);
}
