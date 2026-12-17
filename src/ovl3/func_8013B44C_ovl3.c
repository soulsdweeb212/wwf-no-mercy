#include "common.h"

s32 bzero(void *, s32);
s32 func_800E3664_ovl1();
extern s32 D_800A3E48;

void func_8013B44C_ovl3(void) {
    bzero(((s8 *)&D_800A3E48 + 0x68), 0x2D8);
    func_800E3664_ovl1();
}
