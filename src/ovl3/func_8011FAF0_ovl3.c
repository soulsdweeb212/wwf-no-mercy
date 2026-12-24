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
    u8 pad0[0x10];
    s16 unk10;
} Tex;

Tex *func_800E0E04_ovl1(s32 *, u8 *, s32);
u8 *func_80112BD0_ovl3(s32);
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);

/* func_8011FAF0_ovl3 - name: drawRecordLine(gfx, value, line, points)
 *
 * Draws line `line` of a table of records (12 pixels a line): when value has bit 0x01000000 (and is positive), two
 * numbers of 18 bits (value & 0x3FFFF and value >> 6 & 0x3FFFF, each & 0x3F unless line is 9) with "/" between them;
 * otherwise one: value itself, or "#4-#4" when it is below 0. Line 9 draws a number as func_80112BD0_ovl3's text.
 */
void func_8011FAF0_ovl3(s32 *arg0, s32 arg1, s32 arg2, Pos *arg3) {
    Range x;
    Range y;
    Range slash;
    s32 g;
    s32 i;
    s32 end;
    s32 n;
    s32 w;
    u8 *text;
    Tex *tex;

    g = *arg0;
    y.min = arg3[1].y + arg2 * 12;
    y.max = arg3[2].y + arg2 * 12;
    if (arg1 > 0 && (arg1 & 0x01000000)) {
        slash.min = arg3[6].x;
        slash.max = arg3[7].x;
        if (func_800E0E04_ovl1(&g, "/", 0x80000030) != NULL) {
            func_8011CA60_ovl3(&g, &slash, &y, 0, 0, 14, 14);
        }
        i = 0;
        end = 2;
    } else {
        i = 2;
        end = 3;
    }
    for (; i < end; i++) {
        x.min = arg3[0].x;
        x.max = arg3[1].x;
        if (i == 2) {
            n = arg1;
            w = 0x50;
        } else {
            if (i != 0) {
                n = ((u32)arg1 >> 6) & 0x3FFFF;
                x.min = slash.max;
            } else {
                n = arg1 & 0x3FFFF;
                x.max = slash.min;
            }
            if (arg2 != 9) {
                n &= 0x3F;
            }
            w = 0x23;
        }
        if (n < 0) {
            text = "#4-#4";
        } else if (arg2 == 9) {
            text = func_80112BD0_ovl3(n);
        } else {
            text = (u8 *)(n | 0xC0000000);
        }
        tex = func_800E0E04_ovl1(&g, text, 0x80000032);
        if (tex != NULL) {
            if (n < 0 || tex->unk10 >= w) {
                w = tex->unk10;
            }
            func_8011CA60_ovl3(&g, &x, &y, w, 0, 0, 14);
        }
    }
    *arg0 = g;
}
