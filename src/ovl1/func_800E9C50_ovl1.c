#include "common.h"

void func_80141284_ovl3(void *, s32, s32);
void func_800E99D0_ovl1(s32);
extern u16 *D_80106678;
extern u8 *D_8015ACE4;

void func_800E9C50_ovl1(s32 arg0) {
    func_80141284_ovl3(D_8015ACE4 + 0x440, 9, arg0);
    func_800E99D0_ovl1(D_80106678[arg0]);
}
