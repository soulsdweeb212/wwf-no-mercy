#include "common.h"

extern s32 D_800A10B0;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s8 D_800A9344;
extern u8 D_800A9345;
extern s32 D_800A93C4;
extern s32 D_800A9418;

void func_801068F8_ovl2(s32 arg0) {
    D_800A9345 = 0xFF;
    D_800A9418 = 9;
    D_800A872C = 0x23;
    D_800A9344 = arg0;
    D_800A10D4 = 0;
    D_800A93C4 = 0;
    D_800A10B0 = 0x22;
}
