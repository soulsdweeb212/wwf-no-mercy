#include "common.h"

s32 func_800DF3BC_ovl1(s32, s32);
extern s32 D_800F87EC;
extern s32 D_800F87F0;
extern s32 D_800F87F4;
extern s32 D_800F87F8;
extern s32 D_800F87FC;
extern s32 D_800F8800;

s32 func_800E7188_ovl1(void) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;

    temp_v0_2 = func_800DF3BC_ovl1(0x6A, 0);
    D_800F87EC = temp_v0_2;
    if ((temp_v0_2 == 0) || (temp_v0_3 = func_800DF3BC_ovl1(0x6B, 0), D_800F87F0 = temp_v0_3, (temp_v0_3 == 0)) || (temp_v0_4 = func_800DF3BC_ovl1(0x6C, 0), D_800F87F4 = temp_v0_4, (temp_v0_4 == 0)) || (temp_v0_5 = func_800DF3BC_ovl1(0x6D, 0), D_800F87F8 = temp_v0_5, (temp_v0_5 == 0)) || (temp_v0_6 = func_800DF3BC_ovl1(0x6E, 0), D_800F87FC = temp_v0_6, (temp_v0_6 == 0))) {
        return 0;
    }
    temp_v0 = func_800DF3BC_ovl1(0x6F, 0);
    D_800F8800 = temp_v0;
    return -(temp_v0 != 0);
}