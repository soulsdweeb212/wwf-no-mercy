#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

/* func_8011CD58_ovl3 - name: centreTextRange(slot, x, width)
 *
 * When the text is narrower than width, shrinks the range x by the same share on both sides so that it fits the text,
 * and returns the text's width; otherwise returns width. width 0 returns 0.
 */
s32 func_8011CD58_ovl3(Tex *arg0, Range *arg1, s32 arg2) {
    s32 d;

    if (arg2 == 0) {
        return 0;
    }
    if (arg0->unk10 < arg2) {
        d = arg1->max - arg1->min;
        d -= d * arg0->unk10 / arg2;
        d /= 2;
        arg1->min += d;
        arg1->max -= d;
        arg2 = arg0->unk10;
    }
    return arg2;
}
