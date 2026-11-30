#include "common.h"

extern u8 D_8016D8F8;
extern u8 D_80147D00;
extern f32 D_8016D948;
extern f32 D_8016D94C;

void func_801469D0_ovl5(s32 mode) {
    D_8016D8F8 = mode;
    if (mode == 0) {
        D_80147D00 = 1;
        D_8016D948 = 90.0f;
        D_8016D94C = 1500.0f;
    }
}
