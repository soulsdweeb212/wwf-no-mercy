#include "common.h"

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
    u8 pad0[0x60];
    u16 unk60;
    u8 pad62[6];
    Sub *unk68;
    u8 pad6C[8];
    s16 unk74;
} Obj;

typedef struct {
    u8 pad0[0x108];
    s16 unk108;
} Game;

typedef struct Tex Tex;

extern Game D_800A9478;
void func_8000A3B8(s32 *);
Tex *func_800DD6C4_ovl1(s32, s32);
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);
void func_8011EBB0_ovl3(s32 *, s32, s32, s32, s32, s32);

/* func_8011F304_ovl3 - name: drawPartLabels(gfx, part)
 *
 * Draws two characters' texts (func_800DD6C4_ovl1): 0xF108 or 0xF109 (by +0x60 bit 0x80) in the second pair of
 * points, and 0xF105 + (+0x60 & 0xF) in the first, each centred in 0x40 (func_8011CD58_ovl3). With +0x74 == 1 a frame
 * (func_8011EBB0_ovl3, row 0x810A) first.
 */
void func_8011F304_ovl3(s32 *arg0, Obj *arg1) {
    Range x;
    Range y;
    s32 g;
    Tex *tex;

    g = *arg0;
    if (arg1->unk74 == 1) {
        func_8011EBB0_ovl3(&g, 0x810A, 0, D_800A9478.unk108, 0, 0);
    }
    func_8000A3B8(&g);
    tex = func_800DD6C4_ovl1((arg1->unk60 & 0x80) ? 0xF109 : 0xF108, 0x30);
    if (tex != NULL) {
        x.min = arg1->unk68->unk4[2].x;
        y.min = arg1->unk68->unk4[2].y;
        x.max = arg1->unk68->unk4[3].x;
        y.max = arg1->unk68->unk4[3].y;
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x40));
    }
    tex = func_800DD6C4_ovl1((arg1->unk60 & 0xF) + 0xF105, 0x20);
    if (tex != NULL) {
        x.min = arg1->unk68->unk4[0].x;
        y.min = arg1->unk68->unk4[0].y;
        x.max = arg1->unk68->unk4[1].x;
        y.max = arg1->unk68->unk4[1].y;
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, func_8011CD58_ovl3(tex, &x, 0x40));
    }
    *arg0 = g;
}
