#include "common.h"

extern s32 D_8010453C[];
extern s32 D_800F5594;

void func_800E1D7C_ovl1(void) {
    s32 i;
    for (i = 5; i >= 0; i--) {
        D_8010453C[i - 5] = 0;
    }
    D_800F5594 = -1;
}
