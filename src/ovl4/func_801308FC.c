#include "common.h"

extern s32 D_801593E8;
extern s32 D_801593EC;
extern s32 D_801593F8;
extern s32 D_80162A7C;
extern s32 D_8016B57C;

void func_801308FC(void) {
    D_80162A7C = 0;
    D_801593F8 = 0;
    D_801593E8 = D_8016B57C;
    D_801593EC = D_8016B57C + 0x7080;
}
