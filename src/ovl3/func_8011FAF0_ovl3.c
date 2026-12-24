#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange (two s32s), the type of func_8011CA60_ovl3's x and y below. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x, y, z;
    u16 flag;
} Pos;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E0E04_ovl1 */
Tex *func_800E0E04_ovl1(s32 *, u8 *, s32);
#endif
u8 *func_80112BD0_ovl3(s32);
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), which func_8011CA60_ovl3 takes by its address, as its definition does. */
void func_8011CA60_ovl3(Gfx **, Range *, Range *, s32, s32, s32, s32);
#else
void func_8011CA60_ovl3(s32 *, Range *, Range *, s32, s32, s32, s32);
#endif

/* func_8011FAF0_ovl3 - name: drawRecordLine(gfx, value, line, points)
 *
 * Draws line `line` of a table of records (12 pixels a line): when value has bit 0x01000000 (and is positive), two
 * numbers of 18 bits (value & 0x3FFFF and value >> 6 & 0x3FFFF, each & 0x3F unless line is 9) with "/" between them;
 * otherwise one: value itself, or "#4-#4" when it is below 0. Line 9 draws a number as func_80112BD0_ovl3's text.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64. The text is a MenuKey (port_decls.h): a text's
 * address through menu_key_text, or a number drawn as digits through menu_key_number, which the N64 makes with
 * n | 0xC0000000. The text's entry is its TextSlot (Tex on the N64, whose s16 at +0x10 is the width: the PC reads
 * TextSlot's u16 width as s16). */
void func_8011FAF0_ovl3(Gfx **arg0, s32 arg1, s32 arg2, Pos *arg3) {
    Range x;
    Range y;
    Range slash;
    Gfx *g;
    s32 i;
    s32 end;
    s32 n;
    s32 w;
    MenuKey text;
    TextSlot *tex;

    g = *arg0;
    y.min = arg3[1].y + arg2 * 12;
    y.max = arg3[2].y + arg2 * 12;
    if (arg1 > 0 && (arg1 & 0x01000000)) {
        slash.min = arg3[6].x;
        slash.max = arg3[7].x;
        if (func_800E0E04_ovl1(&g, menu_key_text("/"), 0x80000030) != NULL) {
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
            text = menu_key_text("#4-#4");
        } else if (arg2 == 9) {
            text = menu_key_text(func_80112BD0_ovl3(n));
        } else {
            text = menu_key_number(n);
        }
        tex = func_800E0E04_ovl1(&g, text, 0x80000032);
        if (tex != NULL) {
            if (n < 0 || (s16)tex->width >= w) {
                w = (s16)tex->width;
            }
            func_8011CA60_ovl3(&g, &x, &y, w, 0, 0, 14);
        }
    }
    *arg0 = g;
}
#else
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
#endif
