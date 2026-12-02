#include "common.h"

s32 func_800DF3BC_ovl1(s32, s32);
extern s32 D_800F87EC;
extern s32 D_800F87F0;
extern s32 D_800F87F4;
extern s32 D_800F87F8;
extern s32 D_800F87FC;
extern s32 D_800F8800;

s32 func_800E7188_ovl1(void) {
    s32 ret;

    ret = func_800DF3BC_ovl1(0x6A, 0);
    D_800F87EC = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6B, 0);
    D_800F87F0 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6C, 0);
    D_800F87F4 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6D, 0);
    D_800F87F8 = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6E, 0);
    D_800F87FC = ret;
    if (ret == 0) {
        return 0;
    }
    ret = func_800DF3BC_ovl1(0x6F, 0);
    D_800F8800 = ret;
    return -(ret != 0);
}
