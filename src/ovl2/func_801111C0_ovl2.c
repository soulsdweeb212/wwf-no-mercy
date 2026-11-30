#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u16 unk12;
} Img;

typedef struct {
    u8 pad0[0xE6];
    u16 unkE6;
} Unk801111C0;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

u16 func_80009934(s32, u16, s32);
void func_8000A3B8(Gfx **);
void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
Img *func_800DF3BC_ovl1(s32, s32);
extern s32 D_8012E450[];
extern u16 D_8012E46C[];

void func_801111C0_ovl2(Gfx **arg0, Unk801111C0 *arg1) {
    Gfx *g = *arg0;
    Img *p;
    s32 n;
    s32 k;
    s32 k2;

    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0);
    GW(g++, 0xE3000C00, 0);
    func_8000A3B8(&g);
    n = ((arg1->unkE6 & 0xFF) - 10) / 2 + 1;
    k = ((arg1->unkE6 >> 12) & 7) - 1;
    if (k == 1) {
        k2 = 4;
    } else {
        k2 = (k == 5) ? 6 : 0;
    }
    p = func_800DF3BC_ovl1(D_8012E450[k], D_8012E46C[k]);
    if (p != NULL) {
        func_800DACD8_ovl1(&g, p->unk4, 0, 0x20, 0x82, p->unkC, p->unkE, func_80009934(p->unk0, p->unk12, n), p->unkE);
    }
    if (k2 != 0) {
        p = func_800DF3BC_ovl1(D_8012E450[k2], D_8012E46C[k2]);
        if (p != NULL) {
            func_800DACD8_ovl1(&g, p->unk4, 0, 0x1C0 - p->unkC, 0x5A, p->unkC, p->unkE, func_80009934(p->unk0, p->unk12, n), p->unkE);
        }
    }
    *arg0 = g;
}
