#include "common.h"

extern s32 D_8016DA2C;

/* Counts the timer down; 1 when it has run out. */
s32 func_80108590_ovl5(void) {
    s32 done;

    if (D_8016DA2C <= 0) {
        done = 1;
    } else {
        D_8016DA2C--;
        done = 0;
    }
    return done;
}
