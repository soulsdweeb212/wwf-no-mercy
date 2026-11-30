#include "common.h"

s32 func_801409D4_ovl5();

void func_8011C858_ovl5(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    f32 x;
    f32 y;
    f32 left;
    s32 n = (arg0 == 4 || arg0 == 7) ? 8 : 12;

    if (arg1 >= 0 && (arg3 & 1)) {
        left = -(f32)(n - 1) * 4.0f;
        func_801409D4_ovl5(1, 0x1C, 0x20, &x, &y, 0);
        x += arg1 * 8 + left;
        func_801409D4_ovl5(1, 0x1E, 3, &x, &y, 0);
        if (func_801409D4_ovl5(1, 0x1E, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 0x1E, 0x11, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1E, 0, 5, -1000, 0);
        } else {
            func_801409D4_ovl5(1, 0x1E, 0x10, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1E, 0, 5, -1000, 0);
            func_801409D4_ovl5(1, 0x1E, 0x1F, 5, 0, 1);
        }
    } else {
        func_801409D4_ovl5(1, 0x1E, 0, 0x80, 0, 0);
    }
    if (arg2 >= 0 && (arg3 & 2)) {
        left = -(f32)(n - 1) * 4.0f;
        func_801409D4_ovl5(1, 0x1D, 0x20, &x, &y, 0);
        x += arg2 * 8 + left;
        func_801409D4_ovl5(1, 0x1F, 3, &x, &y, 0);
        if (func_801409D4_ovl5(1, 0x1F, 0x16, 0, 0, 0) != 0) {
            func_801409D4_ovl5(1, 0x1F, 0x11, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1F, 0, 5, -1000, 0);
        } else {
            func_801409D4_ovl5(1, 0x1F, 0x10, 10, 0, 0);
            func_801409D4_ovl5(1, 0x1F, 0, 5, -1000, 0);
            func_801409D4_ovl5(1, 0x1F, 0x1F, 5, 0, 1);
        }
    } else {
        func_801409D4_ovl5(1, 0x1F, 0, 0x80, 0, 0);
    }
}
