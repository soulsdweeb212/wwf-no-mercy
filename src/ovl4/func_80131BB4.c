#include "common.h"

extern u32 D_80162A7C;

s32 func_80131BB4(void) {
    return ((u32) D_80162A7C >> 0x12) & 1;
}
