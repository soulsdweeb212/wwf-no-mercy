#include "common.h"

s32 bcopy(void *, void *, s32);
extern s32 D_80097EC0;
extern s32 D_800A9478;

void func_8013471C_ovl3(s32 arg0, s32 arg1) {
    bcopy((arg0 * 0xC) + (((s8 *)&D_800A9478 + 0x12C)), (arg1 * 8) + (((s8 *)&D_80097EC0 + 0xF8)), 8);
}
