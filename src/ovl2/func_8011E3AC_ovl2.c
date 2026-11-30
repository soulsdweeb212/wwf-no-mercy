#include "common.h"

s32 func_8011E304_ovl2(s32, s32, s32, s32);

void func_8011E3AC_ovl2(s32 arg0, s32 arg1) {
    s32 var_a0;
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;

    var_a3 = arg1;
    if (arg0 == 0) {
        var_a0 = 0;
        var_a1 = 0;
        var_a2 = 0;
        goto block_5;
    }
    var_a0 = 0x80;
    if (var_a3 != 0) {
        var_a1 = 0x80;
        var_a2 = 0x80;
    } else {
        var_a0 = -0x80;
        var_a1 = -0x80;
        var_a2 = -0x80;
block_5:
        var_a3 = 0;
    }
    func_8011E304_ovl2(var_a0, var_a1, var_a2, var_a3);
}