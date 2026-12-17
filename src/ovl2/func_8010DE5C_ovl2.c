#include "common.h"

s32 func_8010CE3C_ovl2();
s32 func_8010D9A4_ovl2();
s32 func_8010DB64_ovl2();
s32 func_8010DD38_ovl2(s32);
s32 func_8010DDCC_ovl2();
s32 func_8011E304_ovl2(s32, s32, s32, s32);
extern s32 D_80133C7C;

void func_8010DE5C_ovl2(void) {
    func_8010CE3C_ovl2();
    func_8011E304_ovl2(0x80, 0x80, 0x80, D_80133C7C);
    func_8010DB64_ovl2();
    func_8010DD38_ovl2(0);
    func_8010D9A4_ovl2();
    func_8010DDCC_ovl2();
}
