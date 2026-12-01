#include "common.h"

extern s32 D_800A4038[];

s32 func_80136934_ovl3(s32 arg0) {
    if (arg0 != D_800A4038[0] && arg0 != D_800A4038[1] && arg0 != D_800A4038[2] && arg0 != D_800A4038[3]) {
        return 1;
    }
    return 0;
}
