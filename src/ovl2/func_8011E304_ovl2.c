#include "common.h"

void func_8011E274_ovl2(s32 *, s32);

void func_8011E304_ovl2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 v[3];

    v[0] = -arg0;
    v[1] = -arg1;
    v[2] = -arg2;
    func_8011E274_ovl2(v, arg3);
}
