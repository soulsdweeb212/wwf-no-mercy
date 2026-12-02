#include "common.h"

extern u16 D_80062C04;

s32 func_8000399C(void) {
    return (s32) (D_80062C04 << 0x10) >> 0x18;
}
