#include "common.h"

void func_8001B3E4(s16);
void func_8001E7A4(s32);
void func_8002173C(s32);
extern s32 D_80106614;
extern s16 D_8015C8E0;
extern s16 D_8015CCD4;

void func_8010DD38_ovl2(s32 arg0) {
    if (D_8015CCD4 != 0) {
        func_8001B3E4(D_8015C8E0);
        D_8015CCD4 = 0;
    }
    if (arg0 != 0) {
        D_80106614 = 0x3FF;
    } else if (D_8015C8E0 >= 0x19) {
        D_80106614 = 0x3FF;
    } else {
        if (D_8015C8E0 < 10) {
            func_8001E7A4(1);
        } else {
            func_8002173C(1);
        }
        D_80106614 = 0;
    }
}
