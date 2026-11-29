#include "common.h"

s32 func_800E7558_ovl1(s32, s32);
extern u16 *D_800F8804;

u16 func_800E75E0_ovl1(s32 arg0, s32 arg1) {
    return D_800F8804[func_800E7558_ovl1(arg0, arg1)];
}
