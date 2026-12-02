#include "common.h"

void func_80017568(s32);
void func_8001E7A4(s32);
void func_800DA494_ovl1(void);
s32 func_800E1DA8_ovl1(s32, s32);
void func_800E430C_ovl1(void *);
void func_8011B674_ovl2(void);
void func_8011E304_ovl2(s32, s32, s32, s32);
void func_8011E3AC_ovl2(s32, s32);
extern s32 D_80097EC0;
extern s32 D_8009ED18;
extern s32 D_800A93C4;
extern s32 D_800A9418;
extern s16 D_800A958A;
extern s16 D_800A958C;
extern s32 D_800AA084;
extern u8 D_800BD5A0;
extern s32 D_800F5510;
extern s32 D_80106370;
extern s32 D_80106470;
extern s32 D_80106518;
extern s32 D_80106610;
extern s32 D_80106614;
extern s32 D_80133B84;
extern s32 D_80133BA0;
extern u8 D_80133BE8[];

void func_8010AEE4_ovl2(void) {
    s32 f;

    D_800F5510 = 0;
    D_80106614 = 0;
    D_8009ED18 = 0;
    D_80097EC0 = 0;
    D_80106610 = 0;
    D_80133B84 = 0;
    D_80106470 = 0;
    D_80133BA0 = 0;
    f = 0;
    switch (D_800A9418) {
    case 9:
        D_80106614 = 0xFF;
        func_8011E3AC_ovl2(0, 0);
        D_80106610 = 1;
        f = 3;
        break;
    case 3:
    case 4:
        if (D_800A9418 == 3) {
            D_80133B84 = 0x29;
        } else {
            D_80133B84 = 8;
        }
        func_800E430C_ovl1(D_80133BE8);
        f = 1;
        func_8011E304_ovl2(-0x80, -0x80, -0x80, 0x10);
        func_800E1DA8_ovl1(2, 0x24);
        break;
    case 7:
    case 8:
        f = 1;
        func_8011E304_ovl2(-0x80, -0x80, -0x80, 0x10);
        func_800E1DA8_ovl1(2, 0xD);
        break;
    case 2:
        if (D_800A93C4 == 2) {
            func_800E1DA8_ovl1(2, 0x24);
        } else {
            switch ((D_800A93C4 != 0) ? D_800A958C : D_800A958A) {
            case 5:
                D_80106370 = 0;
                func_800E1DA8_ovl1(0x24, 0xE);
                break;
            case 4:
                func_800E1DA8_ovl1(0x24, 0x13);
                break;
            default:
                func_800E1DA8_ovl1(2, 0x24);
                break;
            }
        }
        D_80133B84 = 0;
        goto tail; /* kept: with the tail repeated here, sched moves f = 1 to the top of this block and jump2 no longer cross-jumps it into case 0 */
    case 0:
        D_80133B84 = 9;
        if (D_800AA084 >= 0) {
            D_80133BA0 = 0x100;
        }
        func_800E1DA8_ovl1(2, 0x24);
    tail:
        D_80106614 = 0x1FF;
        f = 1;
        break;
    case 1:
    case 5:
    case 6:
        break;
    }
    if (f & 1) {
        D_80106518 = 0;
        func_8001E7A4(1);
    } else {
        D_80106518 = D_800BD5A0;
        func_8001E7A4(0);
    }
    if (!(f & 2)) {
        func_80017568(0);
    }
    func_8011B674_ovl2();
    func_800DA494_ovl1();
}
