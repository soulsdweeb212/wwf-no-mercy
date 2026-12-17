#include "common.h"

s32 func_8011E028_ovl2();
extern s16 D_8010648C;

void func_800DEC64_ovl1(void) {
    if (D_8010648C != 0) {
        func_8011E028_ovl2();
    }
}
