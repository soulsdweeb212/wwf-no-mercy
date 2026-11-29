#include "common.h"

extern s8 D_80104CB8[];

/* The absolute value of arg0 as decimal text. */
s8 *func_800F1634_ovl1(s32 arg0) {
    s8 *p = D_80104CB8;
    s32 d;

    if (arg0 < 0) {
        arg0 = -arg0;
    }
    d = 1;
    while (arg0 / d != 0) {
        d *= 10;
    }
    if (d >= 10) {
        d /= 10;
    }
    while (d > 0) {
        *p++ = arg0 / d % 10 + '0';
        d /= 10;
    }
    *p = 0;
    return D_80104CB8;
}
