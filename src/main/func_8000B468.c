#include "common.h"

s32 func_8000093C(s32);
extern s32 D_80047E98;
extern s32 D_80047E9C;

void func_8000B468(void) {
    if (D_80047E98 != 0) {
        func_8000093C(D_80047E98);
        D_80047E98 = 0;
    }
    if (D_80047E9C != 0) {
        func_8000093C(D_80047E9C);
        D_80047E9C = 0;
    }
}
