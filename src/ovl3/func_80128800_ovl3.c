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
    u8 pad0[0x10];
    s16 unk10;
} Tex;

Tex *func_800DF4D0_ovl1(s32, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);

/* func_80128800_ovl3 - name: drawItemNumber(gfx, part, number, offsetY)
 *
 * Draws number as digits (func_800DF4D0_ovl1) between the box's fifth and fourth points, offsetY lower.
 */
void func_80128800_ovl3(s32 *arg0, Obj *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    s32 g;
    Tex *t;

    g = *arg0;
    y.min = arg1->unk68->unk4[4].y + arg3;
    y.max = arg1->unk68->unk4[3].y + arg3;
    t = func_800DF4D0_ovl1(arg2, 0x30);
    if (t != NULL) {
        x.min = arg1->unk68->unk4[4].x;
        x.max = arg1->unk68->unk4[3].x;
        func_8011CE80_ovl3(&g, t, &x, &y, 0, 0x30);
    }
    *arg0 = g;
}
