#include "common.h"

s32 func_800DD740_ovl1(s32);
s32 func_80122978_ovl3(s32 *, s32, s32, s32, s32, s32);

/* func_80122ABC_ovl3 - name: drawCharTextInBox(gfx, part, box, code, flags, frame)
 *
 * Draws the text of the special character code (func_800DD740_ovl1 gives its characters) in the part's box, through
 * func_80122978_ovl3.
 *
 * Terms:
 *   code    a special character, 0xF0CE and up (func_800DD740_ovl1's tables).
 *   flags   func_80122978_ovl3's: bits 0xFFF0 go to overlay 1's cache, bits 0 to 2 how the text fits the box.
 *   frame   the menus' frame count, by which func_800DAC40_ovl1 moves the box's edges (inferred).
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - part is passed on, but func_80122978_ovl3 does not read it.
 */
void func_80122ABC_ovl3(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 sp18;

    sp18 = *arg0;
    func_80122978_ovl3(&sp18, arg1, arg2, func_800DD740_ovl1(arg3), arg4, arg5);
    *arg0 = sp18;
}
