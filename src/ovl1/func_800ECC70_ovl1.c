#include "common.h"

extern u8 D_80097EC0[];
extern u16 D_800F8E94[];

s32 func_800ECC70_ovl1(s32 arg0, s32 arg1) {
    return D_800F8E94[D_80097EC0[0x11] * 0xE + arg0] + arg1;
}
