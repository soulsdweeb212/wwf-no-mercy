#include "common.h"

extern s32 D_80106370;
extern s32 D_80106450;
extern s32 D_80106454;
extern s32 D_80106464;

void func_8010990C_ovl2(void) {
    s32 var_v0;

    if (D_80106370 > 0) {
        D_80106450 = 3;
        var_v0 = 4;
    } else if (D_80106370 != 0) {
        if (D_80106464 & 0x2000) {
            D_80106450 = 2;
            var_v0 = 1;
        } else {
            D_80106450 = 0;
            var_v0 = 1;
        }
    } else if (D_80106464 & 0x2000) {
        D_80106450 = 2;
        var_v0 = -1;
    } else {
        D_80106450 = 0;
        var_v0 = -1;
    }
    D_80106454 = var_v0;
}