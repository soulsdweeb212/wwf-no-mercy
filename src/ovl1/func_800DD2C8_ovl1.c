#include "common.h"

s32 func_800DD2C8_ovl1(s32 arg0, s32 arg1) {
    switch (arg0 & 7) {
        case 1:
            return 0xFF;
        case 2:
            return arg1 / 2;
        case 3:
            return arg1;
        case 4:
            return arg1 * 4;
        default:
            return arg1 * 2;
    }
}
