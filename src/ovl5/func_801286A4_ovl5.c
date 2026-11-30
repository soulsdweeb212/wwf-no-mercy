#include "common.h"

extern s16 *D_801506B0;

s32 func_801286A4_ovl5(s32 arg0) {
    s16 *p = D_801506B0;
    s32 i;

    for (i = 0; i < 300; i++) {
        if (p[i] == arg0) {
            break;
        }
    }
    if (i == 300) {
        i = 0;
    }
    return i;
}
