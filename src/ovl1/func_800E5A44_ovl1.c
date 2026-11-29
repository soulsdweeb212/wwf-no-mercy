#include "common.h"

void bcopy(void *, void *, s32);
void bzero(void *, s32);
s32 func_8000AE78(void);
void func_800E31C4_ovl1(s32);
void func_800E347C_ovl1(void);
extern u8 *D_800F6134;

void func_800E5A44_ovl1(s32 arg0) {
    s32 n = func_8000AE78();

    bcopy(D_800F6134 + 0x5868, D_800F6134 + (n * 0x114 - 0x114), 0x114);
    bcopy(D_800F6134 + 0x6A68, D_800F6134 + (n * 0xDC + 0x2314), 0xDC);
    bzero(D_800F6134 + 0x5868, 0x12);
    func_800E347C_ovl1();
    func_800E31C4_ovl1(arg0);
}
