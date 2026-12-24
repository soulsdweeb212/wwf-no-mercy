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
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    s32 unk0;
    Pos *unk4;
} Sub;

typedef struct {
    u8 pad0[0x57];
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
    u16 unk62;
    s32 unk64;
    Sub *unk68;
} Obj;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} Unk800A4480;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

extern Unk800A4480 D_800A4480;

void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);
u8 *func_801131CC_ovl3(s32);
Tex *func_800E0E04_ovl1(Gfx **, u8 *, s32);
void func_8011CE80_ovl3(Gfx **, Tex *, Range *, Range *, s32, s32);
void func_8012C85C_ovl3(Gfx **, Obj *, s32, s32);

/* func_8012CD2C_ovl3 - name: drawCardPart(gfx, part)
 *
 * Draws a part of the card screen (inferred): with bit 0x80 its title (picture 0x4C and the text func_801131CC_ovl3
 * gives); else the current match D_800A4480 + 0x1290 (func_8012C85C_ovl3), lit when the part is highlighted.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 */
void func_8012CD2C_ovl3(Gfx **arg0, Obj *arg1) {
    Range x;
    Range y;
    Gfx *g;
    Tex *t;

    g = *arg0;
    GW(g++, 0xE7000000, 0);
    GW(g++, 0xFC5196A3, 0x112CFE7F);
    if (arg1->unk60 & 0x80) {
        x.min = arg1->unk68->unk4[2].x;
        y.min = arg1->unk68->unk4[2].y;
        x.max = arg1->unk68->unk4[3].x;
        y.max = arg1->unk68->unk4[3].y;
        func_80122D88_ovl3(&g, 0x4C, &x, &y);
        t = func_800E0E04_ovl1(&g, func_801131CC_ovl3((arg1->unk60 & 0xF) | 0x8000), 0x30);
        if (t != NULL) {
            x.min = arg1->unk68->unk4[0].x;
            y.min = arg1->unk68->unk4[0].y;
            x.max = arg1->unk68->unk4[1].x;
            y.max = arg1->unk68->unk4[1].y;
            func_8011CE80_ovl3(&g, t, &x, &y, 0, 0x50);
        }
    } else if (arg1->unk57 == 0) {
        func_8012C85C_ovl3(&g, arg1, D_800A4480.unk1290, 0);
    } else {
        func_8012C85C_ovl3(&g, arg1, D_800A4480.unk1290, 0x80);
    }
    *arg0 = g;
}
