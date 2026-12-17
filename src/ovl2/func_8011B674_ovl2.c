#include "common.h"

s32 func_8011B5E8_ovl2();
s32 func_8011B62C_ovl2();
extern s32 D_800F5510;

void func_8011B674_ovl2(void) {
    func_8011B5E8_ovl2();
    if (D_800F5510 != 0) {
        func_8011B62C_ovl2();
    }
}
