#include "common.h"

extern s32 *D_8015379C;
extern s32 *D_8015387C;
extern s16 D_80153A84;

void func_800E0158(void) {
    s32 temp_v1;

    temp_v1 = *D_8015379C;
    if (!(temp_v1 & 0x80) && (D_80153A84 < 3)) {
        *D_8015379C = temp_v1 | 0x80;
        *D_8015387C |= 0x80;
    }
}
