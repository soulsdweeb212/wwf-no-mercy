#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u16 D_80148168[];

void func_800DABC0_ovl1(s32, Range *, Range *);
Tex *func_800E06D8_ovl1(Gfx **, s32);
void func_8011C5D4_ovl3(Gfx **, s32, Tex *, Range *, Range *, s32, s32);

s32 func_80122BF8_ovl3(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    Gfx *g;
    s32 n;

    g = *arg0;
    func_800DABC0_ovl1(arg3, &x, &y);
    n = (arg2 & 0xFF) * 2;
    if (D_80148168[n] != 0) {
        GW(g++, 0xFC5196A3, 0x112CFE7F);
        func_8011C5D4_ovl3(&g, arg1, func_800E06D8_ovl1(&g, D_80148168[n]), &x, &y, 2, 0);
    } else {
        GW(g++, 0xFC51FEA3, 0x44FE773B);
        func_8011C5D4_ovl3(&g, arg1, NULL, &x, &y, 2, 0);
    }
    GW(g++, 0x07000206, 0x604);
    if (D_80148168[n] == 0) {
        GW(g++, 0xE7000000, 0);
        GW(g++, 0xFC5196A3, 0x112CFE7F);
    }
    *arg0 = g;
    return D_80148168[n];
}
