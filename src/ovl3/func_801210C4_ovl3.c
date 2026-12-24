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
    u8 pad0[0x61];
    u8 unk61;
    u16 unk62;
    u8 pad64[4];
    Sub *unk68;
} Obj;

extern u8 *D_800F6130;
void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);
void func_8011E2B4_ovl3(s32 *, s32, s32, s32, Range *, Range *);

/* func_801210C4_ovl3 - name: drawTitleList(gfx, part)
 *
 * Draws eight titles from D_800F6130[+0x61] on, 16 pixels apart (func_80120D98_ovl3, wide), and a scroll bar for
 * them (func_8011E2B4_ovl3, total +0x62).
 */
void func_801210C4_ovl3(s32 *arg0, Obj *arg1) {
    Range x;
    Range y;
    s32 g;
    s32 i;
    s32 n;

    g = *arg0;
    n = arg1->unk61;
    for (i = 0; i < 8; i++) {
        func_80120D98_ovl3(&g, arg1, D_800F6130[n + i], i * 16 - 16, 1);
    }
    x.min = arg1->unk68->unk4[9].x;
    x.max = arg1->unk68->unk4[10].x;
    y.min = arg1->unk68->unk4[9].y - 0x10;
    y.max = arg1->unk68->unk4[10].y + 0x60;
    func_8011E2B4_ovl3(&g, n, 8, arg1->unk62, &x, &y);
    *arg0 = g;
}
