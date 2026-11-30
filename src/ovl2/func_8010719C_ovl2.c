#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DB0D0_ovl1(Gfx *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_800E0890_ovl1(Gfx **, s32, s32, s32, s32, s32);
extern u16 D_800F612C[][2];
extern u8 D_F3780[];

void func_8010719C_ovl2(Gfx **arg0, s32 arg1) {
    s32 pad[2];
    Gfx *g = *arg0;
    s32 n;
    s32 w;
    s32 i;

    GW(g++, 0xDE000000, D_F3780);
    switch (arg1) {
    case 0x15:
        arg1 = 0;
        n = 3;
        w = 0x18;
        break;
    case 0x16:
        arg1 = 0;
        n = 2;
        w = 0x20;
        break;
    default:
        n = 1;
        w = 0x40;
        break;
    }
    for (i = 0; i < n; i++) {
        if (func_800E0890_ovl1(&g, D_800F612C[arg1 + i][0], 1, 0, 6, 0) != 0) {
            func_800DB0D0_ovl1(g++, 0, (i << 7) / n + 0xB0, 0x40, ((i + 1) << 7) / n + 0xB0, 0x60, 0x40 - w, 0, w + 0x3F, 0x1F);
        }
    }
    *arg0 = g;
}
