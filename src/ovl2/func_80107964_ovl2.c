#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800E20C4_ovl1(u8 *);
void func_80117830_ovl2(Gfx **);
extern u8 D_800F3840[];
extern Gfx *D_801338F0;
extern u8 D_801338FC[];
extern Gfx *D_801339D0;
extern u8 D_801339DC[];
extern u8 D_F36C8[];
extern u8 D_F37D0[];

void func_80107964_ovl2(Gfx **arg0) {
    Gfx *g = *arg0;

    D_801339D0 = g;
    func_800E20C4_ovl1(D_801339DC);
    GW(g++, 0xDE000000, D_F37D0);
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    D_801338F0 = g;
    func_800E20C4_ovl1(D_801338FC);
    GW(g++, 0xDE000000, D_F36C8);
    GW(g++, 0xFA000000, 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    func_80117830_ovl2(&g);
    *arg0 = g;
}
