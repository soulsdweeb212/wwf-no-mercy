#include "common.h"

s32 func_8010A89C_ovl3(s32, s32);
s32 func_8010A908_ovl3(s32);

s32 func_8010A960_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 n;

    if (func_8010A908_ovl3(arg0) >= 0) {
        n = arg1;
        do {
            n += arg2;
            if (n >= 4) {
                n = 0;
            }
            if (n < 0) {
                n = 3;
            }
            if (n == arg1) {
                return arg1;
            }
        } while (func_8010A89C_ovl3(arg0, n) != 0);
        return n;
    }
    return arg1;
}
