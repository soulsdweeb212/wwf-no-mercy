#include "common.h"

extern s32 D_800F295C;
extern s32 D_80133BBC;

void func_80108910_ovl2(void) {
    s32 temp_v1;

    if (D_800F295C != 0) {
        temp_v1 = D_800F295C - D_80133BBC;
        D_800F295C = temp_v1;
        D_80133BBC += 2;
        if (temp_v1 <= 0) {
            D_800F295C = 0;
        }
    }
}