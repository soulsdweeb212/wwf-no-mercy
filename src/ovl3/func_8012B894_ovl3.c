#include "common.h"

#ifdef TARGET_PC
/* PC: Range is port_decls.h's MenuRange, which the functions declared there take. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u16 flag;
} Pos;

typedef struct {
    u8 pad0[0x1E];
    u8 unk1E;
    u8 pad1F;
    u16 unk20;
} Rec;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_800DD740_ovl1, func_8000A830 and func_8011D5C8_ovl3. The cursor is a Gfx pointer
 * (an s32 on the N64), and each text's address goes in a key (port_decls.h, MenuKey). */
void func_8012B894_ovl3(Gfx **gfx, Pos *points, Rec *record) {
    Range x;
    Range y;
    Gfx *g;
    u8 n;
    s32 k;
    s32 mode;
    MenuKey text;

    g = *gfx;
    y.min = points[4].y;
    y.max = points[5].y;
    n = record->unk1E;
    k = n & 7;
    if (n == 5) {
        x.min = points[2].x;
        x.max = points[9].x;
        text = menu_key_text(func_800DD740_ovl1(0xF1B0));
        func_8011D5C8_ovl3(&g, text, 0x30, &x, &y, 0x8000, 0x90);
    } else {
        mode = (n & 8) ? 0x430 : 0x30;
        x.min = points[3].x;
        x.max = points[9].x;
        text = menu_key_text(func_8000A830(record->unk20, k - 1));
        func_8011D5C8_ovl3(&g, text, mode, &x, &y, 0x8000, 0x90);
        x.min = points[14].x;
        x.max = points[2].x;
        text = menu_key_text(func_800DD740_ovl1(0xF65A));
        func_8011D5C8_ovl3(&g, text, 0x30, &x, &y, 0x8000, 0x60);
    }
    *gfx = g;
}
#else
u8 *func_800DD740_ovl1(s32);
u8 *func_8000A830(s32, s32);
void func_8011D5C8_ovl3(s32 *, u8 *, s32, Range *, Range *, s32, s32);

/* func_8012B894_ovl3 - name: drawMatchResult(gfx, box, match)
 *
 * Draws the result line of a match on the card (inferred): for result 5 character 0xF1B0, otherwise the winner's
 * name (func_8000A830 of +0x20 and result - 1) and character 0xF65A.
 *
 * Worth knowing:
 *   - No C file calls it (inferred).
 */
void func_8012B894_ovl3(s32 *arg0, Pos *arg1, Rec *arg2) {
    Range x;
    Range y;
    s32 g;
    u8 n;
    s32 k;
    s32 mode;

    g = *arg0;
    y.min = arg1[4].y;
    y.max = arg1[5].y;
    n = arg2->unk1E;
    k = n & 7;
    if (n == 5) {
        x.min = arg1[2].x;
        x.max = arg1[9].x;
        func_8011D5C8_ovl3(&g, func_800DD740_ovl1(0xF1B0), 0x30, &x, &y, 0x8000, 0x90);
    } else {
        mode = (n & 8) ? 0x430 : 0x30;
        x.min = arg1[3].x;
        x.max = arg1[9].x;
        func_8011D5C8_ovl3(&g, func_8000A830(arg2->unk20, k - 1), mode, &x, &y, 0x8000, 0x90);
        x.min = arg1[14].x;
        x.max = arg1[2].x;
        func_8011D5C8_ovl3(&g, func_800DD740_ovl1(0xF65A), 0x30, &x, &y, 0x8000, 0x60);
    }
    *arg0 = g;
}
#endif
