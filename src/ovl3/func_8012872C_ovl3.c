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
    u8 pad0[0x68];
    Sub *unk68;
} Obj;

typedef struct {
    u16 unk0;
    u16 unk2;
} Item;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

s32 func_80112FF4_ovl3(s32);
Tex *func_800DF3BC_ovl1(s32, s32);
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);

/* func_8012872C_ovl3 - name: drawItemName(gfx, part, item, offsetY)
 *
 * Draws the name of item (func_80112FF4_ovl3 of its +2) between the box's sixth and fifth points, offsetY lower.
 */
void func_8012872C_ovl3(s32 *arg0, Obj *arg1, Item *arg2, s32 arg3) {
    Range x;
    Range y;
    s32 g;
    Tex *t;

    g = *arg0;
    y.min = arg1->unk68->unk4[0].y + arg3;
    y.max = arg1->unk68->unk4[1].y + arg3;
    t = func_800DF3BC_ovl1(func_80112FF4_ovl3(arg2->unk2), 0x30);
    if (t != NULL) {
        x.min = arg1->unk68->unk4[5].x;
        x.max = arg1->unk68->unk4[4].x;
        func_8011CE80_ovl3(&g, t, &x, &y, 0, func_8011CD58_ovl3(t, &x, 0x20));
    }
    *arg0 = g;
}
