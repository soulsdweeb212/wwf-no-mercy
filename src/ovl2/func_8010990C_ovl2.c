#include "common.h"

extern s32 D_80106370;
extern s32 D_80106450;
extern s32 D_80106454;
extern s32 D_80106464;

void func_8010990C_ovl2(void) {
    s32 dir;

    if (D_80106370 > 0) {
        D_80106450 = 3;
        dir = 4;
    } else if (D_80106370 != 0) {
        if (D_80106464 & 0x2000) {
            D_80106450 = 2;
            dir = 1;
        } else {
            D_80106450 = 0;
            dir = 1;
        }
    } else if (D_80106464 & 0x2000) {
        D_80106450 = 2;
        dir = -1;
    } else {
        D_80106450 = 0;
        dir = -1;
    }
    D_80106454 = dir;
}
