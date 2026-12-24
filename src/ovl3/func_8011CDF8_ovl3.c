#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h's MenuRange, the type that port_decls.h declares this file's function with. */
typedef MenuRange Range;
#else
typedef struct {
    s32 min;
    s32 max;
} Range;
#endif

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

/* func_8011CDF8_ovl3 - name: alignTextRangeRight(slot, x, width)
 *
 * As func_8011CD58_ovl3, but moves only x's min: the text keeps its right edge.
 */
#ifdef TARGET_PC
/* PC: the text's entry is port_decls.h's TextSlot (Tex on the N64, which reads only the width at +0x10, signed: lh).
 * TextSlot's width is a u16, so the PC reads it as s16 as the N64 does. */
s32 func_8011CDF8_ovl3(TextSlot *slot, Range *x, s32 width) {
    s32 d;

    if (width == 0) {
        return 0;
    }
    if ((s16)slot->width < width) {
        d = x->max - x->min;
        d -= d * (s16)slot->width / width;
        x->min += d;
        width = (s16)slot->width;
    }
    return width;
}
#else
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
#endif
