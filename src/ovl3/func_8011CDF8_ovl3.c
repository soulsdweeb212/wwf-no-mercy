#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

/* func_8011CDF8_ovl3 - name: alignTextRangeRight(slot, x, width)
 *
 * As func_8011CD58_ovl3, but moves only x's min: the text keeps its right edge.
 */
s32 func_8011CDF8_ovl3(Tex *arg0, Range *arg1, s32 arg2) {
    s32 d;

    if (arg2 == 0) {
        return 0;
    }
    if (arg0->unk10 < arg2) {
        d = arg1->max - arg1->min;
        d -= d * arg0->unk10 / arg2;
        arg1->min += d;
        arg2 = arg0->unk10;
    }
    return arg2;
}
