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

typedef struct {
    u8 pad0[0xDA];
    struct {
        s16 unk0;
        u8 pad2[0x20];
    } unkDA[1];
} Save;

extern Save D_800BD4D0;
void func_8012C85C_ovl3(s32 *, Obj *, s32, s32);
void func_8011E2B4_ovl3(s32 *, s32, s32, s32, Range *, Range *);

/* func_801211D4_ovl3 - name: drawEntryList(gfx, part)
 *
 * Draws up to four entries from +0x61 on (func_8012C85C_ovl3, those whose word in D_800BD4D0's rows at +0xDA is not
 * 0) and, for five or more (+0x62), a scroll bar.
 */
void func_801211D4_ovl3(s32 *arg0, Obj *arg1) {
    Range x;
    Range y;
    s32 g;
    s32 i;
    s32 n;

    g = *arg0;
    n = arg1->unk61;
    for (i = 0; i < 4; i++) {
        if (D_800BD4D0.unkDA[n + i].unk0 != 0) {
            func_8012C85C_ovl3(&g, arg1, n + i, 0x81);
        }
    }
    if (arg1->unk62 >= 5) {
        x.min = arg1->unk68->unk4[12].x;
        x.max = arg1->unk68->unk4[13].x;
        y.min = arg1->unk68->unk4[12].y - 0x26;
        y.max = y.min + 0x98;
        func_8011E2B4_ovl3(&g, n, 4, arg1->unk62, &x, &y);
    }
    *arg0 = g;
}
