#include "common.h"

extern u16 D_80104D08[];

s32 func_80144318_ovl3(void) {
    s32 i;
    s32 sum;

    for (i = 0, sum = 0; i < 5; i++) {
        sum += D_80104D08[i];
    }
    return 0xF - sum;
}
