#include "common.h"

extern u16 D_800F6850[];

u16 func_800E7BF8_ovl1(s32 arg0, u16 *arg1) {
    return arg1[D_800F6850[arg0]];
}
