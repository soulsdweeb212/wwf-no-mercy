#include "common.h"

s32 func_8011B83C_ovl2(s32, s32, s32);
s32 func_8011DCD8_ovl2(s32);

void func_8011B62C_ovl2(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        func_8011DCD8_ovl2(var_s0);
        func_8011B83C_ovl2(0, 0, 1);
        var_s0 += 1;
    } while (var_s0 < 0x12C);
}