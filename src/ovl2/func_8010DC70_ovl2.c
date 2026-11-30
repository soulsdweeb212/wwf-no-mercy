#include "common.h"

void func_8001E7A4(s32);
void func_8002173C(s32);
void func_8011D2F8_ovl2(s32, s32, s32);
extern s32 D_80097EC0;
extern s32 D_80106614;
extern u8 D_80125870[];
extern s16 D_8015C8E0;
extern s16 D_8015CCD4;
extern s16 D_8015CD30;
extern s16 D_8015CD78;

s32 func_8010DC70_ovl2(s32 arg0) {
    func_8001E7A4(0);
    func_8002173C(0);
    D_8015C8E0 = D_80125870[arg0];
    if (D_8015C8E0 < 0x19) {
        if (D_8015CD30 != D_8015C8E0 || (D_80097EC0 & 0x10000) != D_8015CD78) {
            D_8015CD30 = D_8015C8E0;
            D_8015CD78 = D_80097EC0 & 0x10000;
            func_8011D2F8_ovl2(-1, 0, 0);
            D_80106614 = 0x3FF;
            D_8015CCD4 = 1;
        }
    }
    return -(D_8015C8E0 >= 0x19);
}
