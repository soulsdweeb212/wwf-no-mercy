#include "common.h"

s32 func_8000A830(s32, s32);
extern s32 D_800A4038;
extern s32 D_800A8958;

void func_801089B4_ovl2(s32 arg0) {
    s32 temp_v0;

    temp_v0 = arg0 * 4;
    func_8000A830(*(s32 *)((u8 *)&D_800A4038 + temp_v0), *(s32 *)((u8 *)&D_800A8958 + temp_v0));
}