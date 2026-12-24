#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x10];
} Vtx;

typedef struct {
    s32 x0;
    s32 y0;
    s32 x1;
    s32 y1;
} Rect;

typedef struct {
    u8 pad0[0x60];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x120];
} Menu;

typedef struct {
    u8 pad0[0x10A];
    s16 unk10A;
} S800A9478;

extern s16 D_800457A4;
extern Menu D_80158360[];
extern Rect D_80149058[];
extern s32 D_800BD948; /* D_800BD930 + 0x18 */
extern Rect D_80149078[];
extern s32 D_80149FB4;
extern S800A9478 D_800A9478;
extern char D_80154B0C[];

s8 func_8000AB9C(u16, s32);
void func_80113DB4_ovl3(Gfx **, Vtx *, u16, s32, s32, s32, s32, s32, s32, u8);
void func_80114294_ovl3(Gfx **, u16, s32, s32, s32, s32, u8);
void func_800DCB14_ovl1();

/* func_80114CBC_ovl3 - name: drawRunSlots(gfx, vtx)
 *
 * The slots' panel of game modes 1 and 3: two boxes, the selected entry's wrestler picture (0x45B3 + byte 0x3C of his
 * looks, func_8000AB9C) with its frame, and "n / count" with D_800BD948 + 1 (no more than D_800A9478 +0x10A) and
 * D_800A9478 +0x10A (inferred: the match of a run and how many there are).
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   entry      one of a menu record's 0x88-byte entries (the record's +0x14 points to them): +0x4A its flags (bit 0
 *              hides it), +0x60 what it shows.
 */
void func_80114CBC_ovl3(Gfx **arg0, Vtx *arg1) {
    Gfx *g = *arg0;
    Menu *m = &D_80158360[D_800457A4];
    Part *part = &m->unk14[m->unk4];
    Rect *r = D_80149058;
    s32 i;
    u16 id;

    for (i = 0; i < 2; i++) {
        func_80113DB4_ovl3(&g, arg1, 0x459A, 3, r->x0, r->y0, r->x1, r->y1, 2, 0x80);
        r++;
        arg1 += 4;
    }
    r = D_80149078;
    id = func_8000AB9C(part->unk62, part->unk60 & 3) + 0x45B3;
    func_80114294_ovl3(&g, id, r->x0, r->y0, r->x1, r->y1, 0xFF);
    r++;
    func_80113DB4_ovl3(&g, arg1, 0x459D, 0, r->x0, r->y0, r->x1, r->y1, 4, D_80149FB4 * 5 - 0x80);
    func_80114294_ovl3(&g, 0x459C, r->x0, r->y0, r->x1, r->y1, 0xFF);
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    GW(g++, 0xFA000000, 0x91FF20FF);
    func_800DCB14_ovl1(&g, D_800BD948 + 1 < D_800A9478.unk10A ? D_800BD948 + 1 : D_800A9478.unk10A, 0x16D, 0x82, 0xFF, 0x8030, 0x23, 0x10);
    func_800DCB14_ovl1(&g, D_80154B0C, 0x17E, 0x8C, 0xFF, 0x8030, 0x64, 0x64);
    func_800DCB14_ovl1(&g, D_800A9478.unk10A, 0x190, 0x91, 0xFF, 0x8030, 0x23, 0x10);
    *arg0 = g;
}
