#include "common.h"

s32 func_8000ADC8(s32, s32);

s32 func_80109EA8_ovl2(s32 arg0, s32 arg1, u16 *arg2) {
    s32 v = func_8000ADC8(arg0, arg1);
    s32 i = 0;

    while (arg2[i * 2] != 0) {
        if (arg2[i * 2] == v) {
            break;
        }
        i++;
    }
    return arg2[i * 2 + 1];
}
