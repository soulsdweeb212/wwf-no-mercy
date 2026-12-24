#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

/* func_8011FADC_ovl3 - name: drawNothing(gfx)
 *
 * Does nothing: reads the cursor and stores it back.
 *
 * Terms:
 *   part  one thing on a menu screen, a 0x88-byte entry that func_80106B14_ovl3 hands to a drawing function by its kind
 *         (+0x60's high byte): +0x54 its frame count, +0x56 its opacity, +0x57 its highlight, +0x68 the address of a
 *         record whose +0x4 is the part's box (its points: x, y, s, t, an s16 each).
 *
 * Worth knowing:
 *   - func_80106B14_ovl3 calls it with the part as a second argument.
 */
#ifdef TARGET_PC
/* PC: the cursor is a Gfx * (pc_rules 3.12), an s32 on the N64. */
void func_8011FADC_ovl3(Gfx **arg0) {
    Range x; /* unused */
    Range y;
    Gfx *g;

    g = *arg0;
    *arg0 = g;
}
#else
void func_8011FADC_ovl3(s32 *arg0) {
    Range x; /* unused */
    Range y;
    s32 g;

    g = *arg0;
    *arg0 = g;
}
#endif
