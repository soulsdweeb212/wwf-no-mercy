#include "common.h"

s32 func_8003D530(s32 *, s32, s32);
s32 func_8003D590(s32 *, s32, s32 *);
extern s32 D_800A8448;
extern s32 D_800A8454;

void func_8003D660(s8 *arg0) {
    s32 sp10;

    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xD2000000);
    func_8003D590(&D_800A8448, D_800A8454, &sp10);
    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xD2000000);
    func_8003D590(&D_800A8448, D_800A8454, &sp10);
    *arg0 = (s8) sp10;
}
