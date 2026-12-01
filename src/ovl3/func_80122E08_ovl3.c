#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    s32 unk4;
} Sub;

typedef struct {
    u8 pad0[0xF];
    u8 unkF;
    u8 pad10[4];
    u16 unk14;
} ItemDef;

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[9];
    u8 unk61;
    u8 pad62[2];
    ItemDef *unk64;
    Sub *unk68;
} Part;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern u8 D_8014816B[][4];
extern u16 D_80148494[];

void func_80122FBC_ovl3(Gfx **, Part *, s32);
void func_8011BD60_ovl3(Gfx *, s32, s32);
s32 func_80122BF8_ovl3(Gfx **, s32, s32, s32);
void func_80122ABC_ovl3(Gfx **, Part *, s32, s32, s32, s32);

void func_80122E08_ovl3(Gfx **arg0, Part *arg1, s32 arg2) {
    Gfx *g;
    s32 n;
    s32 flags;

    g = *arg0;
    if (arg1->unk57 == 0) {
        func_80122FBC_ovl3(&g, arg1, arg1->unk68->unk4);
    }
    if (arg1->unk64->unkF & 0x20) {
        func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
    } else if (arg1->unk57 != 0) {
        func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
    } else {
        GW(g++, 0xFA000000, arg1->unk56);
    }
    func_80122BF8_ovl3(&g, arg1->unk68->unk4, arg2, arg1->unk54);
    if (arg1->unk57 != 0 || (arg1->unk64->unkF & 0x20)) {
        func_8011BD60_ovl3(g++, 0, arg1->unk56);
    }
    n = D_8014816B[arg1->unk61][0] * 2;
    flags = D_80148494[n + 1];
    if (arg1->unk64->unkF & 0x20) {
        flags &= 0x68CF;
        flags |= 0x35;
    } else if (arg1->unk64->unk14 & 0x400) {
        flags &= ~0x1730;
        flags |= 0x8031;
    }
    func_80122ABC_ovl3(&g, arg1, arg1->unk68->unk4, D_80148494[n], flags, 0);
    *arg0 = g;
}
