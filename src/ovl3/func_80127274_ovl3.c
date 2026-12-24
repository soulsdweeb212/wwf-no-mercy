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
    u8 pad0[0x54];
    s16 unk54;
    u8 unk56;
    u8 unk57;
    u8 pad58[8];
    u16 unk60;
} Part;

void func_8000A3B8(Gfx **);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011BD60_ovl3(Gfx *, s32, s32);
void func_8011CE80_ovl3(Gfx **, s32, Range *, Range *, s32, s32);
void func_8011EBB0_ovl3(Gfx **, s32, s32, s32, s32, s32);
void func_80122D88_ovl3(Gfx **, s32, Range *, Range *);

/* func_80127274_ovl3 - name: drawListRow(gfx, part, box, offsetX, offsetY, text, right, width, flags)
 *
 * Draws one row of a scrolling list (inferred): its back (picture 0x51, unless bit 2 of flags), then text from the
 * box's fifth point moved by offsetX, offsetY, up to right; bit 1 draws the back unlit, flags 0 adds the arrow
 * func_8011EBB0_ovl3 0x810F.
 */
void func_80127274_ovl3(Gfx **arg0, Part *arg1, Pos *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    Range x;
    Range y;
    Gfx *g;
    s32 dx2;

    g = *arg0;
    if (arg8 == 0) {
        func_8011EBB0_ovl3(&g, 0x810F, arg1->unk60, arg1->unk54, arg3, arg4);
    }
    if (!(arg8 & 2)) {
        s32 dx = arg3 - 4;

        y.min = arg2[4].y + arg4;
        y.max = arg2[5].y + arg4;
        x.min = arg2[4].x + dx;
        x.max = arg6 + arg3;
        if (!(arg8 & 1)) {
            func_8011BD60_ovl3(g++, arg1->unk57, arg1->unk56);
            func_800DAC40_ovl1(arg1->unk54, &x, &y);
        } else {
            func_8011BD60_ovl3(g++, 0x80, arg1->unk56);
        }
        func_80122D88_ovl3(&g, 0x51, &x, &y);
    }
    func_8011BD60_ovl3(g++, 0, arg1->unk56);
    dx2 = arg3 - 4;
    y.min = arg2[4].y + arg4;
    y.max = arg2[5].y + arg4;
    x.min = arg2[4].x + arg3;
    x.max = arg6 + dx2;
    func_8000A3B8(&g);
    func_8011CE80_ovl3(&g, arg5, &x, &y, 0, arg7);
    *arg0 = g;
}
