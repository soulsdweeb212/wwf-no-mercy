#include "common.h"

extern u8 D_800785C8;

s32 func_8001EB04(void) {
    return ((u8) D_800785C8 >> 7) ^ 1;
}
