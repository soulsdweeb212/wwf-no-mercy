#include "common.h"

s32 func_80018218();
s32 func_80018248();
extern s32 D_80158330;

void func_801415C0_ovl3(void) {
    if (D_80158330 < 0) {
        func_80018218();
    } else if (D_80158330 > 0) {
        func_80018248();
    }
    D_80158330 = 0;
}
