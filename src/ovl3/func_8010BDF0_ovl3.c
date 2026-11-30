#include "common.h"

extern u8 D_8009ED20[];

s32 func_8010BDF0_ovl3(s32 n) {
    s32 sum = 0;
    s32 i;
    s32 next;

    for (i = 0; i < 4; i++) {
        next = sum + D_8009ED20[i + 4];
        if (n < next) {
            break;
        }
        sum = next;
    }
    return sum | ((i & 3) << 8);
}
