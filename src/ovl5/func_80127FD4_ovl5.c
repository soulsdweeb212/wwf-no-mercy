#include "common.h"

s32 func_8000093C(s32);
s32 func_80127AD0_ovl5(s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
s32 func_80145754_ovl5();
extern s32 D_801506B0;

void func_80127FD4_ovl5(void) {
    func_801409D4_ovl5(1, 0, 0, 0x80, 0, 3);
    func_80127AD0_ovl5(3, 0);
    func_80145754_ovl5();
    func_801409D4_ovl5(1, 0xD, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x4F, 0xF, 5, 0, 0);
    if (D_801506B0 != 0) {
        func_8000093C(D_801506B0);
        D_801506B0 = 0;
    }
}
