#include "common.h"

void func_80017568(s32);
void func_80109BAC_ovl2(void);
s32 func_80109F88_ovl2(s32, s32);
extern s32 D_8009ED18;
extern s32 D_8009ED1C;
extern s16 D_8009EDD4;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
extern s32 D_800AA084;
extern s32 D_801056CC;
extern s32 D_801056E0;
extern s32 D_801056EC;
extern s32 D_80105814;
extern s32 D_80106138;
extern s32 D_80106260;
extern s32 D_801064B0;
extern s32 D_801064B4;
extern s32 D_801064B8;
extern s32 D_801064BC;
extern s32 D_80133B8C;
extern s32 D_80133B90;

void func_8010A860_ovl2(void) {
    D_801056CC = 0xFF;
    D_80105814 = D_801056E0 = D_801064B0 = D_801064B4 = D_801064B8 = D_801064BC = -1;
    D_80106138 = 0;
    D_8009ED18 = 0;
    D_800A10D4 = 0;
    D_800A9418 = 0;
    D_800A93C4 = 0;
    if (D_800AA084 >= 0) {
        D_800A872C = 0x2C;
    } else {
        D_800A872C = func_80109F88_ovl2(2, 0);
    }
    D_80106260 = 0;
    D_801056EC = -1;
    D_80133B8C = 0;
    D_80133B90 = 0;
    func_80109BAC_ovl2();
    D_8009EDD4 = 1;
    func_80017568(0);
    D_8009ED1C = 1;
}
