#include "common.h"

extern u16 D_80097EEC;
extern s32 D_800A4038[];

s32 func_800ED820_ovl1(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800A4038[i] == D_80097EEC) {
            return i;
        }
    }
    return 0;
}
