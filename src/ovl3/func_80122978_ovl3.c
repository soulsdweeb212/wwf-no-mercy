#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type of the ranges that func_8011CD58_ovl3 and func_8011CE80_ovl3 take there. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} Box;

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000A3B8 (it takes the cursor, a Gfx * on the PC, by its address), func_800DF3BC_ovl1,
 * func_8011CD58_ovl3, func_8011CDF8_ovl3 and func_8011CE80_ovl3. */
void func_800DAC40_ovl1(s32, Range *, Range *);
#else
s32 func_800DF3BC_ovl1(s32, s32);
void func_8000A3B8(s32 *);
s32 func_8011CD58_ovl3(s32, Range *, s32);
s32 func_8011CDF8_ovl3(s32, Range *, s32);
void func_800DAC40_ovl1(s32, Range *, Range *);
void func_8011CE80_ovl3(s32 *, s32, Range *, Range *, s32, s32);
#endif

/* func_80122978_ovl3 - name: drawTextInPartBox(gfx, part, box, text, flags, frame)
 *
 * Draws a text (func_800DF3BC_ovl1 with flags & 0xFFF0) in the box of the first two points, grown by func_800DAC40_ovl1
 * at frame, as wide as the second point's s (the first's when 0; 14/24 of it for flags with 4 and without 0x8000),
 * centred (flag 1) or right-aligned (flag 2).
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - The part is not read.
 *   - func_80122ABC_ovl3 passes a character's text (func_800DD740_ovl1) as the key.
 */
#ifdef TARGET_PC
/* PC: the types of port_decls.h: the cursor is a Gfx **, the box is MenuPoints (Box on the N64: +0x0, +0x2 the first
 * corner, +0x4 its s; +0x8, +0xA the second, +0xC its s), the text a MenuKey and its entry its TextSlot, where the
 * N64 keeps the cursor, the text and the entry in s32s. The part is not read (the N64 code never reads a1). */
void func_80122978_ovl3(Gfx **gfx, void *part, MenuPoint *box, MenuKey text, s32 flags, s32 frame) {
    Range x;
    Range y;
    Gfx *g;
    TextSlot *tex;
    s32 w;

    (void)part; /* not read, as on the N64 */
    g = *gfx;
    tex = func_800DF3BC_ovl1(text, flags & 0xFFF0);
    if (tex != NULL) {
        func_8000A3B8(&g);
        x.min = box[0].x;
        y.min = box[0].y;
        x.max = box[1].x;
        y.max = box[1].y;
        w = box[1].s;
        if (w == 0) {
            w = box[0].s;
        }
        if ((flags & 0x8004) == 4) {
            w *= 14;
            w /= 24;
        }
        if (flags & 1) {
            w = func_8011CD58_ovl3(tex, &x, w);
        } else if (flags & 2) {
            w = func_8011CDF8_ovl3(tex, &x, w);
        }
        func_800DAC40_ovl1(frame, &x, &y);
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, w);
    }
    *gfx = g;
}
#else
void func_80122978_ovl3(s32 *arg0, s32 arg1, Box *arg2, s32 arg3, s32 arg4, s32 arg5) {
    Range x;
    Range y;
    s32 g;
    s32 tex;
    s32 w;

    g = *arg0;
    tex = func_800DF3BC_ovl1(arg3, arg4 & 0xFFF0);
    if (tex != 0) {
        func_8000A3B8(&g);
        x.min = arg2->unk0;
        y.min = arg2->unk2;
        x.max = arg2->unk8;
        y.max = arg2->unkA;
        w = arg2->unkC;
        if (w == 0) {
            w = arg2->unk4;
        }
        if ((arg4 & 0x8004) == 4) {
            w *= 14;
            w /= 24;
        }
        if (arg4 & 1) {
            w = func_8011CD58_ovl3(tex, &x, w);
        } else if (arg4 & 2) {
            w = func_8011CDF8_ovl3(tex, &x, w);
        }
        func_800DAC40_ovl1(arg5, &x, &y);
        func_8011CE80_ovl3(&g, tex, &x, &y, 0, w);
    }
    *arg0 = g;
}
#endif
