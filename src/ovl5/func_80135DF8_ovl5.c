#include "common.h"

s32 func_80135DF8_ovl5(s32 arg0) {
    s32 sign = 1;
    s32 step;

    if (arg0 < 0) {
        sign = -1;
        arg0 = -arg0;
    }
    step = 1;
    while (arg0 >= step * 10) {
        step *= 10;
    }
    return sign * step;
}
