#include "common.h"

void func_8010B254_ovl3(s32, s32, s32);
extern s32 D_800A4038[];
extern s32 D_800A8958[];

void func_8010B468_ovl3(s32 arg0, s32 i, s32 flags) {
    func_8010B254_ovl3(arg0, D_800A4038[i], D_800A8958[i] | flags);
}
