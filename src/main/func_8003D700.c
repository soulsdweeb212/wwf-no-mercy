#include "common.h"

s32 func_8003D530(s32 *, s32, s32);
extern s32 D_800A8448;
extern s32 D_800A8454;

void func_8003D700(void) {
    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xD2000000);
    func_8003D530(&D_800A8448, D_800A8454, 0);
}
