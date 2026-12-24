#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

Tex *func_800E0E04_ovl1(s32 *, s32, s32);
s32 func_8011CD58_ovl3(Tex *, Range *, s32);
s32 func_8011CDF8_ovl3(Tex *, Range *, s32);
void func_8011CE80_ovl3(s32 *, Tex *, Range *, Range *, s32, s32);

/* func_8011D5C8_ovl3 - name: drawTextInBox(gfx, text, textFlags, x, y, flags, width)
 *
 * Draws a text (by its key, through func_800E0E04_ovl1 with textFlags) in the ranges x and y: centred
 * (func_8011CD58_ovl3) for flag 0x8000, right-aligned (func_8011CDF8_ovl3) for 0x4000, from the first vertex slot in
 * flags' low byte.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - Callers pass a text's address as the key (func_80120D98_ovl3 and the part drawers that follow it).
 */
void func_8011D5C8_ovl3(s32 *arg0, s32 arg1, s32 arg2, Range *arg3, Range *arg4, s32 arg5, s32 arg6) {
    s32 g;
    s32 w;
    Tex *t;

    g = *arg0;
    t = func_800E0E04_ovl1(&g, arg1, arg2);
    if (t != NULL) {
        if (arg5 & 0x8000) {
            w = func_8011CD58_ovl3(t, arg3, arg6);
        } else if (arg5 & 0x4000) {
            w = func_8011CDF8_ovl3(t, arg3, arg6);
        } else {
            w = arg6;
        }
        func_8011CE80_ovl3(&g, t, arg3, arg4, arg5 & 0xFF, w);
    }
    *arg0 = g;
}
