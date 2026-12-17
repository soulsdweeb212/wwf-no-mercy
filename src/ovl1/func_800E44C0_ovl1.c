#include "common.h"

s32 func_8000093C(s32);
extern s32 D_800F612C;
extern s32 D_800F6130;

void func_800E44C0_ovl1(void) {
    if (D_800F612C != 0) {
        func_8000093C(D_800F612C);
        D_800F612C = 0;
        func_8000093C(D_800F6130);
        D_800F6130 = 0;
    }
}
