#include "common.h"

void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);

void func_800DD634_ovl1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_800DD5A4_ovl1((arg0 & 0x0FFFFFFF) | 0xC0000000, arg1, arg2, arg3, arg4);
}
