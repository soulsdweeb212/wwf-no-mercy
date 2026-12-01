#include "common.h"

extern s32 D_8014E1F4[];

s32 func_801293F4_ovl3(s32 arg0) {
    s32 i;

    i = 0;
    if (arg0 == 0) {
        i = 5;
    } else {
        for (i = 0; i < 4; i++) {
            if (arg0 >= 0x24 - i * 10) {
                break;
            }
        }
    }
    return D_8014E1F4[i];
}
