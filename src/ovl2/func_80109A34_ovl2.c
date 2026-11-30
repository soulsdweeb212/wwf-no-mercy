#include "common.h"

s32 func_8000AD94(s32, s32);
extern s32 D_800A4038[];
extern s32 D_800A8958[];

s32 func_80109A34_ovl2(s32 arg0) {
    if (D_800A4038[arg0 + 2] == func_8000AD94(D_800A4038[arg0], 0x22) && D_800A8958[arg0 + 2] == func_8000AD94(D_800A4038[arg0], 0x26)) {
        return 1;
    }
    return 0;
}
