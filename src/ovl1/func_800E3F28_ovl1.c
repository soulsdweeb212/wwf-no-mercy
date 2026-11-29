#include "common.h"

void bzero(void *, s32);
void func_80004EE8(void);
extern u8 *D_800F6134;

void func_800E3F28_ovl1(void) {
    bzero(D_800F6134 + 0x6F90, 0x88);
    D_800F6134[0x6F91] = 0xFF;
    func_80004EE8();
}
