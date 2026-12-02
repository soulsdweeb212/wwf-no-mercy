#include "common.h"

s16 func_8000AAF4(s16, s32);
extern s16 D_80159070;
extern s16 D_80159072;

s32 func_800E22D8(s16 arg0, s32 arg1) {
    s16 temp_v0;

    D_80159072 = arg0;
    if ((arg0 < 0) || (temp_v0 = func_8000AAF4(arg0, arg1 & 0xFFFF), D_80159070 = temp_v0, (((u32) (temp_v0 & 0xFFFF) < 0x50U) == 0))) {
        D_80159070 = -1;
    }
    return D_80159070 > 0;
}
