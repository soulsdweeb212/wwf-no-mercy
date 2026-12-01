#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s32 unk8;
} Ent;

typedef struct {
    Ent *unk0;
    u32 unk4;
} Page;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

s32 func_8000AE38(s32);
void func_800DC3C0_ovl1(Gfx **, s32, s16, s16, s16, u16, u16);
void func_800DD094_ovl1(Gfx **, s32, s16, s16, s32, u16, u16);
s32 func_800DD740_ovl1(s32);
void func_800DE4D4_ovl1(Gfx **, s32, s32, s32, s32, s32, s32);
void func_80113A30_ovl3(Gfx **, s32, s32, s32);
void func_801144EC_ovl3(Gfx **, s32, s32);
void func_80116A18_ovl3(Gfx **, s32, s32, s32);
void func_8011733C_ovl3(Gfx **, s32, Ent *, s32, s32);
void func_80117344_ovl3(Gfx **, s32, s32, u16);
void func_8011750C_ovl3(Gfx **, s32, s16, u16);
void func_80117630_ovl3(Gfx **);
extern u16 D_80147F60[];
extern u16 D_80148494[];

void func_80117714_ovl3(Gfx **arg0, Page *arg1, s32 arg2, s32 arg3) {
    Gfx *g = *arg0;
    Ent *e;
    u32 i;
    s32 id;
    s32 n;

    GW(g++, 0xFA000000, arg2 & 0xFF);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    for (i = 0, e = arg1->unk0; i < arg1->unk4; i++, e++) {
        id = e->unk0 & 0xEFFFFFFF;
        if (id < 0) {
            func_800DD094_ovl1(&g, id, e->unk4, e->unk6, arg2, e->unk8, arg3);
        } else if (id >= 0xF0CF && id < 0xF953) {
            func_800DD094_ovl1(&g, func_800DD740_ovl1(id), e->unk4, e->unk6, arg2, e->unk8, arg3);
        } else {
            switch ((u32)e->unk0 & 0xFF00) {
            case 0x2100:
            case 0x7900:
                break;
            case 0xF000:
                func_800DD094_ovl1(&g, func_800DD740_ovl1(D_80148494[(id - 0xF000) * 2]), e->unk4, e->unk6, arg2, D_80148494[(id - 0xF000) * 2 + 1] | e->unk8, arg3);
                break;
            case 0x3100:
                n = e->unk0 & 0xFF;
                func_801144EC_ovl3(&g, arg2, func_8000AE38(n));
                func_80113A30_ovl3(&g, func_8000AE38(n), ((u32)id >> 16) & 3, arg2);
                break;
            case 0x2200:
                func_80116A18_ovl3(&g, e->unk0 & 0xFF, e->unk6, arg2);
                break;
            case 0x7000:
                func_8011733C_ovl3(&g, e->unk0 & 0xFF, e, arg2, arg3);
                break;
            case 0xA00:
                func_800DE4D4_ovl1(&g, e->unk0 & 0xF, e->unk4, e->unk6, arg2, e->unk8, arg3);
                break;
            case 0x1500:
                func_80117344_ovl3(&g, e->unk0 & 0xFF, e->unk6, e->unk8);
                break;
            case 0x1300:
                func_8011750C_ovl3(&g, e->unk0 & 0xFF, e->unk6, e->unk8);
                break;
            case 0:
                if (id == 0xF) {
                    func_80117630_ovl3(&g);
                } else {
                    func_800DC3C0_ovl1(&g, D_80147F60[id], e->unk4, e->unk6, arg2, e->unk8, arg3);
                }
                break;
            }
        }
    }
    *arg0 = g;
}
