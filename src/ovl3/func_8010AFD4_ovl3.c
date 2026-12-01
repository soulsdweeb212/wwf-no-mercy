#include "common.h"

s32 func_8010AEC4_ovl3(s32);

s32 func_8010AFD4_ovl3(s32 arg0, s32 arg1) {
    s32 n;

    if (arg1 < 0) {
        arg0--;
        if (arg0 >= 0) {
            return arg0;
        }
        if (func_8010AEC4_ovl3(3) >= 0) {
            return 3;
        }
        if (func_8010AEC4_ovl3(2) >= 0) {
            return 2;
        }
        return func_8010AEC4_ovl3(1) >= 0;
    }
    if ((u32)arg0 < 3) {
        n = arg0 + 1;
        if (func_8010AEC4_ovl3(n) >= 0) {
            return n;
        }
    }
    return 0;
}
