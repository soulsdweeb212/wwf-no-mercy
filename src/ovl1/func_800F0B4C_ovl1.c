#include "common.h"

s32 func_800F0B10_ovl1(s32);
extern u8 *D_80104C48;

u8 *func_800F0B4C_ovl1(s32 arg0) {
    return D_80104C48 + (func_800F0B10_ovl1(arg0 & 0xFF) * 0x120 + 0x24);
}
