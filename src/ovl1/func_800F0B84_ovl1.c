#include "common.h"

u8 *func_800F0B4C_ovl1(s32);

u8 func_800F0B84_ovl1(s32 arg0) {
    return *func_800F0B4C_ovl1(arg0 & 0xFF);
}
