#include "common.h"

s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);

void func_8010ACA0_ovl5(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_801409D4_ovl5(0, var_s0 + 0x17, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, var_s0 + 0x1D, 0xF, 5, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 6);
    func_801409D4_ovl5(0, 0x23, 0xF, 5, 0, 3);
    func_801409D4_ovl5(0, 0x2D, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2E, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2B, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x33, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x2F, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 0x4C, 0x12, 5, 0, 0);
    if (func_801409D4_ovl5(0, 0x36, 0x16, 0, 0, 0) != 0) {
        func_801409D4_ovl5(0, 0x36, 0xF, 5, 0, 0);
        func_801409D4_ovl5(0, 0x35, 0xF, 5, 0, 0);
    }
}