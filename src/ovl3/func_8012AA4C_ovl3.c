#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    s8 unk0;
    s8 unk1;
} Spot;

void func_8012AA4C_ovl3(Spot *arg0, Range *arg1, Range *arg2, s32 arg3) {
    s32 w;
    s32 h;

    if (arg3 != 0) {
        w = 18;
        h = 12;
    } else {
        w = 16;
        h = 11;
    }
    arg1->min = (arg0->unk0 - w) * (0.75 * 0.75);
    arg1->max = (arg0->unk0 + w) * (0.75 * 0.75);
    arg2->min = (arg0->unk1 - h) * (0.75 * 0.8);
    arg2->max = (arg0->unk1 + h) * (0.75 * 0.8);
}
