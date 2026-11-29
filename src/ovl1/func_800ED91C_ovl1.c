#include "common.h"

extern u16 D_80097EF0;
extern s32 D_800A4038;

s32 func_800ED91C_ovl1(s32 arg0) {
    if (D_800A4038 != D_80097EF0) {
        if (arg0 == 1) {
            return 2;
        }
        if (arg0 == 2) {
            return 1;
        }
    }
    return arg0;
}
