#include "common.h"

extern u8 D_801502E8[];

u8 func_8013DDD4_ovl3(s32 arg0) {
    return D_801502E8[(arg0 & 0x7F) * 3 + 2];
}
