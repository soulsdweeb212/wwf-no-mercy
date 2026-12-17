#include "common.h"

s32 func_800007D4(s32);
s32 func_800E18E4_ovl1(s32 *);
s32 func_80108574_ovl3();
s32 func_8010A458_ovl3();
s32 func_8011C5B0_ovl3();
extern s32 D_800457A0;
extern s32 D_800F5CF0;
extern s32 D_80155624;
extern s32 D_80155628;
extern s32 D_8015562C;
extern s32 D_80155634;
extern s32 D_80155638;
extern f32 D_80155640;

void func_80108B10_ovl3(void) {
    func_800E18E4_ovl1(&D_800F5CF0);
    D_800457A0 = 0;
    D_80155634 = 0;
    D_80155640 = 1.0f;
    D_8015562C = func_800007D4(0x12000);
    D_80155638 = func_800007D4(0xA000);
    D_80155624 = func_800007D4(0x11000);
    D_80155628 = func_800007D4(0x6F00);
    func_80108574_ovl3();
    func_8010A458_ovl3();
    func_8011C5B0_ovl3();
}
