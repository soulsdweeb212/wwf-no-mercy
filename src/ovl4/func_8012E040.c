#include "common.h"

extern u32 D_80159350;
extern u32 D_80159354;
extern s16 D_80159358[];
s32 func_80036110();
s32 func_8012E07C();
s32 func_8012DFF4();

s32 func_8012E040(s32 a) {
    if (a != 0) return a >= func_8012DFF4();
    return 0;
}


