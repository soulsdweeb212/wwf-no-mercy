#include "common.h"

extern u16 D_80062C06;

s32 func_80003A90(void) {
    return (s32) (D_80062C06 << 0x10) >> 0x18;
}
