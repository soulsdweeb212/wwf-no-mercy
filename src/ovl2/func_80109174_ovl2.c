#include "common.h"

void func_800E1FE0_ovl1(s32, s32);
void func_8011DC30_ovl2(s32);
extern s32 D_8009ED18;
extern s32 D_801056A8[];
extern s32 D_801056AC;
extern s32 D_80106260;
extern s32 D_80106464;
extern s32 D_80106620;
extern s32 D_80106624;
extern s32 D_801066DC;
extern s32 D_80125828;
extern s32 D_8012582C;

void func_80109174_ovl2(void) {
    switch (D_801066DC) {
    case 0:
        if (D_8009ED18 >= 0xE0) {
            D_8009ED18 = 0x40;
        }
        break;
    case 1:
        D_80106620 = 4;
        D_80106624 = 4;
        break;
    case 4:
        if (D_8009ED18 >= 0xF0) {
            D_8009ED18 = 0xF0;
        }
        break;
    case 5:
        if (D_80106464 & 0x1000) {
            D_8012582C = 0;
            D_80106620 = 6;
            D_80106624 = 6;
        } else {
            D_80106620 = 8;
            D_80106624 = 8;
            func_800E1FE0_ovl1(4, 0xD);
            D_8009ED18 = 0x100;
        }
        break;
    case 6:
        if (D_80125828 == 0xB) {
            switch (D_8012582C) {
            case 0x68:
            case 0x78:
            case 0x88:
                func_8011DC30_ovl2(0);
                break;
            case 0xB0:
            case 0xC0:
            case 0xD0:
                func_8011DC30_ovl2(1);
                break;
            }
        }
        if (D_8009ED18 < 0x100) {
            D_8009ED18 = 0x100;
        }
        if (D_8009ED18 >= 0x150) {
            D_8009ED18 = 0x150;
        }
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        if (D_8009ED18 == 0x100) {
            func_800E1FE0_ovl1(4, 0x28);
        }
        D_8012582C++;
        break;
    case 7:
        D_80106620 = 8;
        D_80106624 = 8;
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        D_801056A8[0]++;
        D_801056AC++;
        func_800E1FE0_ovl1(4, 0xD);
        break;
    case 8:
        if (D_8009ED18 < 0x100) {
            D_8009ED18 = 0x100;
        }
        {
            s32 t = D_80106260 - 0x100;

            D_80106260 = t + D_8009ED18;
        }
        break;
    case 2:
    case 3:
        break;
    }
}
