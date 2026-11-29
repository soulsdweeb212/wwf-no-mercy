#include "common.h"

extern s32 D_80097EC0;

void func_800ECCC4_ovl1(s32 arg0) {
    s32 temp_a1;

    temp_a1 = arg0 >> 3;
    *(((s8 *)&D_80097EC0 + 0xC6) + temp_a1) = *(((s8 *)&D_80097EC0 + 0xC6) + temp_a1) | (1 << (arg0 & 7));
}