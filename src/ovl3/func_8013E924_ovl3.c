#include "common.h"

extern s32 D_801582A0;
extern s32 D_801582A4;
extern s32 D_801582AC;
extern s32 D_8015B818;
extern s32 D_8015B81C;

void func_8013E924_ovl3(void) {
    if (D_801582AC != 0) {
        D_801582A4 = 5;
        D_801582A0 = D_8015B81C / 10;
        return;
    }
    D_801582A0 = D_8015B818 % 6;
    D_801582A4 = D_8015B818 / 6;
}
