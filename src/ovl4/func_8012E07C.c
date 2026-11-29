#include "common.h"

extern u32 D_80159350;
extern u32 D_80159354;
extern s16 D_80159358[];
s32 func_80036110();
s32 func_8012E07C();
s32 func_8012DFF4();

s32 func_8012E07C() {
    s32 r;
    do {
        D_80159350 = D_80159350 * 0x5D588B65 + D_80159354;
        r = (D_80159350 & 0xFFFFF) / 1000;
    } while (r >= 1000);
    return r;
}

