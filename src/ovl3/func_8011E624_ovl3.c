#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x56];
    u8 unk56;
    u8 pad57[0xA];
    u8 unk61;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Obj;

void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011E2B4_ovl3(Gfx **, s32, s32, s32, Range *, Range *);

void func_8011E624_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 first;
    s32 count;
    s32 n;

    g = *arg0;
    first = arg1->unk61;
    count = arg1->unk62 & 0xFF;
    n = arg1->unk62 >> 8;
    x.min = arg1->unk68->unk4[0].x;
    y.min = arg1->unk68->unk4[0].y;
    x.max = arg1->unk68->unk4[1].x;
    y.max = arg1->unk68->unk4[1].y;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    GW(g++, 0xE3001001, 0x8000);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    func_8011E2B4_ovl3(&g, first, count, n, &x, &y);
    *arg0 = g;
}
