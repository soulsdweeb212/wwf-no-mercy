#include "common.h"

extern s32 D_800F295C;
extern s32 D_80133C70;

void func_8010CE3C_ovl2(void) {
    s32 temp_v1;

    if (D_800F295C != 0) {
        temp_v1 = D_800F295C - D_80133C70;
        D_800F295C = temp_v1;
        D_80133C70 += 2;
        if (temp_v1 <= 0) {
            D_800F295C = 0;
        }
    }
}