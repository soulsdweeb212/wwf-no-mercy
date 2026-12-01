#include "common.h"

s32 func_80131860_ovl3(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    while (TRUE) {
        arg0 += arg3;
        if (arg2 >= 0 && arg0 == arg2) {
            continue;
        }
        if (arg2 >= 0 && arg0 == 5) {
            continue;
        }
        if (arg0 >= arg1 && arg0 < 5) {
            continue;
        }
        if (arg0 >= 6) {
            arg0 = -1;
            continue;
        }
        if (arg0 < 0) {
            arg0 = 6;
            continue;
        }
        return arg0;
    }
}
