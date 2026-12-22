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
    u8 pad0[0x54];
    s16 unk54;
    u8 pad56[0xB];
    u8 unk61;
    u8 pad62[6];
    Sub *unk68;
} Obj;

typedef struct {
    s8 unk0[4];
} Team;

extern Team D_800F612C[];
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
void func_8012096C_ovl3(Gfx **, s32, Range *, Range *);

void func_80120C00_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Pos *pos;
    s32 n;
    s32 tex;

    g = *arg0;
    pos = arg1->unk68->unk4;
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    x.min = pos[2].x;
    y.min = pos[2].y;
    x.max = pos[3].x;
    y.max = pos[3].y;
    func_800DAC40_ovl1(arg1->unk54, &x, &y);
    n = arg1->unk61;
    tex = 0x50;
    if (D_800F612C[n].unk0[3] < 0) {
        tex = 0x4F;
    }
    func_80122D88_ovl3(&g, tex, &x, &y);
    x.min = pos[2].x;
    y.min = pos[2].y;
    x.max = pos[3].x;
    y.max = pos[3].y;
    func_8012096C_ovl3(&g, n, &x, &y);
    *arg0 = g;
}
