#include "common.h"

u8 *func_800096D0(u8 *, s32, s32);
u8 *func_800DD7E8_ovl1(u8 *, s32);

void func_800DD81C_ovl1(u8 *arg0, u32 arg1) {
    s32 n;

    n = arg1 / 6000;
    if (n != 0) {
        arg0 = func_800DD7E8_ovl1(func_800096D0(arg0, n, 0), 0xF1A6);
    }
    n = arg1 / 60 - n * 100;
    if (n < 10) {
        *arg0++ = '0';
    }
    arg0 = func_800DD7E8_ovl1(func_800096D0(arg0, n, 0), 0xF1A8);
    n = arg1 % 60;
    if (n < 10) {
        *arg0++ = '0';
    }
    func_800DD7E8_ovl1(func_800096D0(arg0, n, 0), 0xF1A9);
}
