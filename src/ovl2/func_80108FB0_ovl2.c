#include "common.h"

void func_80108970_ovl2(s32, s32, s32);
extern s32 D_80104CD8[];

void func_80108FB0_ovl2(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_80108970_ovl2(arg0, arg1, arg3);
    D_80104CD8[arg0] = arg2;
}
