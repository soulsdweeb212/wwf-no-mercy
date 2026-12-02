#include "common.h"

s32 func_8011E304_ovl2(s32, s32, s32, s32);

void func_8011E3AC_ovl2(s32 arg0, s32 arg1) {
    s32 x;
    s32 y;
    s32 z;
    s32 mode;

    mode = arg1;
    if (arg0 == 0) {
        x = 0;
        y = 0;
        z = 0;
    } else if (mode != 0) {
        x = 0x80;
        y = 0x80;
        z = 0x80;
        func_8011E304_ovl2(x, y, z, mode);
        return;
    } else {
        x = -0x80;
        y = -0x80;
        z = -0x80;
    }
    func_8011E304_ovl2(x, y, z, 0);
}
