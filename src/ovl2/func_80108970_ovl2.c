#include "common.h"

extern s32 D_800A4038;
extern s32 D_800A8958;
extern s32 D_801064B0;
extern s32 D_80106660;

void func_80108970_ovl2(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a0;
    s32 temp_a1;

    temp_a1 = arg1 * 4;
    temp_a0 = arg0 * 4;
    *(s32 *)((u8 *)&D_801064B0 + temp_a0) = *(s32 *)((u8 *)&D_800A4038 + temp_a1);
    *(s32 *)((u8 *)&D_80106660 + temp_a0) = (*(s32 *)((u8 *)&D_800A8958 + temp_a1) & 3) | arg2;
}