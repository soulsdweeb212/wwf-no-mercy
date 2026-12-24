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
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    s16 x, y, z;
    u16 flag;
    s16 s, t;
    u8 r, g, b, a;
} Vtx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[0x10];
    Sub *unk68;
} Obj;

extern Vtx *D_80158328;

void func_8011BD60_ovl3(Gfx *, s32, s32);
u32 func_80034AE0(Vtx *);
void func_8011C128_ovl3(Vtx *, s32, s32, s32, s32, s32, s32);
s32 func_800DD670_ovl1(Gfx **, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);

/* func_80120288_ovl3 - name: drawTenLines(gfx, part)
 *
 * Draws ten dark bars 12 pixels apart in the part's box and over them the character texts 0xF150 to 0xF159
 * (func_800DD670_ovl1), 0x50 wide.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_80120288_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    s32 i;
    s32 tex;

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    func_8011BD60_ovl3(g++, 0, arg1->unk56 * 0x60 / 256);
    GW(g++, 0xFC51FEA3, 0x44FE773B);
    x.min = arg1->unk68->unk4[0].x;
    x.max = arg1->unk68->unk4[2].x;
    for (i = 0; i < 10; i++) {
        y.min = arg1->unk68->unk4[0].y;
        y.min += (i - 5) * 12;
        y.max = arg1->unk68->unk4[2].y;
        y.max += (i - 5) * 12;
        GW(g++, 0x01004008, func_80034AE0(D_80158328));
        func_8011C128_ovl3(D_80158328++, x.min, y.min, x.max, y.max, 0, 0xFF);
        D_80158328 += 3;
        GW(g++, 0x07000206, 0x604);
    }
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    for (i = 0; i < 10; i++) {
        tex = func_800DD670_ovl1(&g, i + 0xF150, 0x30);
        if (tex != 0) {
            x.min = arg1->unk68->unk4[0].x;
            x.max = arg1->unk68->unk4[1].x;
            y.min = arg1->unk68->unk4[0].y + (i - 5) * 12;
            y.max = arg1->unk68->unk4[1].y + (i - 5) * 12;
            func_8011CE80_ovl3(&g, tex, &x, &y, 4, 0x50);
        }
    }
    *arg0 = g;
}
