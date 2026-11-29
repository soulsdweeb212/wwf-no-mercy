#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_800DACD8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32);
void func_800DB9E8_ovl1(Gfx **, void *, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 D_800F2958;
extern u8 D_800F295F;
extern u8 D_800F3840[];
extern void *D_8010651C;
extern u8 D_F36C8[];

void func_800DE1E0_ovl1(Gfx **arg0, s32 arg1) {
    Gfx *g = *arg0;

    GW(g++, 0xDE000000, D_F36C8);
    GW(g++, 0xE3001201, 0);
    GW(g++, 0xE3001001, 0);
    GW(g++, 0xFC119623, 0xFF2FFFFF);
    if (arg1 != 0) {
        GW(g++, 0xE200001C, 0x442048);
        GW(g++, 0xFA000000, (D_800F295F << 24) | (D_800F295F << 16) | (D_800F295F << 8) | 0xFF);
    } else {
        GW(g++, 0xE200001C, 0x4041C8);
        GW(g++, 0xFA000000, D_800F295F | 0xFFFFFF00);
    }
    if (D_800F2958 == 0) {
        GW(g++, 0xE3000C00, 0);
        func_800DACD8_ovl1(&g, D_8010651C, 2, 0, 0, 0x1E0, 0xF0, 0x1E0, 0xF0);
    } else {
        GW(g++, 0xE3000C00, 0x80000);
        func_800DB9E8_ovl1(&g, D_8010651C, 2, D_800F2958, D_800F2958, 0x1E0, 0xF0, 0x1E0 - D_800F2958 * 2, 0xF0 - D_800F2958 * 2, 0x1E0);
    }
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
