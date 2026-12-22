#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
    s16 unk18;
    s16 unk1A;
} Box;

typedef struct {
    s32 unk0;
    Box *unk4;
} Sub;

typedef struct {
    u8 pad0[0x68];
    Sub *unk68;
} Obj;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

void func_8000A3B8(Gfx **);

void func_80120D18_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Box *b;

    g = *arg0;
    b = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    x.min = b->unk10;
    y.min = b->unk12;
    x.max = b->unk18;
    y.max = b->unk1A;
    func_8000A3B8(&g);
    *arg0 = g;
}
