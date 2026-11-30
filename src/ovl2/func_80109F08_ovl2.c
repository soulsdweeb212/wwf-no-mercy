#include "common.h"

s32 func_80109EA8_ovl2(s32, s32, s32 *);
extern s32 D_800A4038[];
extern s32 D_800F53C0;
extern s32 D_800F54DC;
extern s32 D_80106464;
extern s32 D_80133B94;

void func_80109F08_ovl2(void) {
    s32 temp_s0;

    temp_s0 = func_80109EA8_ovl2(D_800A4038[D_80133B94], 0x7F, &D_800F53C0);
    D_80106464 = temp_s0 | (func_80109EA8_ovl2(D_800A4038[D_80133B94], 0x80, &D_800F54DC) << 0x10);
}