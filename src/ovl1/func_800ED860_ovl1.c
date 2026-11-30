#include "common.h"

extern u16 D_80097EEC;
extern s32 D_800A4038[];
extern s32 D_800A957C;

s32 func_800ED860_ovl1(s32 arg0) {
    if (D_800A957C & 4) {
        u16 id = D_80097EEC;

        if (D_800A4038[0] == id && (arg0 & 3) == 1) {
            return 1;
        }
        if (D_800A4038[1] == id && (arg0 & 3) == 2) {
            return 1;
        }
        if (D_800A4038[2] == id && (arg0 & 3) == 3) {
            goto one;
        }
        return 2;
    }
    if (D_800A957C & 8) {
        if (D_800A4038[2] == D_80097EEC) {
            if (arg0 == 1) {
                return 2;
            }
            if (arg0 == 2) {
            one:
                return 1;
            }
        }
    }
    return arg0;
}
