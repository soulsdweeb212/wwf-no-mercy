#include "common.h"

void func_80003BD0(s32 *, u16);
void *func_800DF3BC_ovl1(s32, s32);
void *func_80110698_ovl2(s32, s32);

void *func_80110820_ovl2(s32 arg0) {
    s32 sp10[4];

    if (arg0 == 0 || arg0 >= 0x4C03) {
        return NULL;
    }
    func_80003BD0(sp10, arg0);
    if (sp10[2] < 0x831) {
        return func_80110698_ovl2(arg0, 0);
    }
    if (sp10[2] < 0x1831) {
        return func_80110698_ovl2(arg0, 1);
    }
    return func_800DF3BC_ovl1(arg0, 0);
}
