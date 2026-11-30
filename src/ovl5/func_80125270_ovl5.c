#include "common.h"

s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);

void func_80125270_ovl5(void) {
    s32 var_s0;

    func_801409D4_ovl5(1, 4, 0xF, 5, 0, 3);
    var_s0 = 0;
    do {
        func_801409D4_ovl5(1, var_s0 + 0x10, 0x12, 5, 0, 0);
        var_s0 += 1;
    } while (var_s0 < 6);
    func_801409D4_ovl5(1, 0x16, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0, 0xF, 5, 0, 3);
}