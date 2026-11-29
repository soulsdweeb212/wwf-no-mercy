#include "common.h"

u8 *func_80007F94(u8 *, u8 *);
extern u8 D_80103284[];
extern u8 D_80103288[];

void func_800DDCE8_ovl1(u8 *arg0, s32 arg1, s32 arg2) {
    s32 div;
    s32 seen;
    s32 i;
    s32 d;

    div = 10000;
    seen = 0;
    if (arg2 != 0) {
        arg0 = func_80007F94(arg0, D_80103284);
    }
    for (i = 0; i < 5; i++) {
        d = arg1 / div;
        if (d != 0) {
            *arg0++ = d + '0';
            seen = 1;
        } else if (seen) {
            *arg0++ = '0';
        }
        if (i == 2) {
            if (seen) {
                *arg0++ = ',';
            }
        }
        arg1 %= div;
        div /= 10;
    }
    func_80007F94(arg0, D_80103288);
}
