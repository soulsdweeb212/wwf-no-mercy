#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
} Tex;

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
