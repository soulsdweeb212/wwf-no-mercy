#include "common.h"

s8 *func_800096D0(s8 *, s32, s32);
s8 *func_800DD7E8_ovl1(s8 *, s32);

void func_800DDB74_ovl1(s8 *arg0, s32 arg1, s32 arg2) {
    s8 *p = arg0;
    s32 n;

    n = arg1 / 8;
    if (arg2 != 0 && n / 10 == 0) {
        *p++ = ' ';
    }
    p = func_800DD7E8_ovl1(func_800096D0(p, n, 0), 0xF1A7);
    n = (arg1 - arg1 / 8 * 8) * 10;
    if (n / 10 == 0) {
        *p++ = '0';
    }
    func_800DD7E8_ovl1(func_800096D0(p, n, 0), 0xF1A8);
}
