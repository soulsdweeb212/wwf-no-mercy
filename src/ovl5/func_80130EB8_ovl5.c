#include "common.h"

s32 func_80130EB8_ovl5(s32 arg0) {
    s32 step = 1;

    arg0 = -arg0;
    while (arg0 >= step * 10 && step != 1000) {
        step *= 10;
    }
    return step;
}
