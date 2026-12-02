#include "common.h"

s32 func_8010A89C_ovl3(s32, s32);

s32 func_8010A908_ovl3(s32 arg0) {
    s32 i;

    i = 0;
    do {
        if (func_8010A89C_ovl3(arg0, i) != 0) {
            i++;
        } else {
            return i;
        }
    } while (i < 4);
    return -1;
}
