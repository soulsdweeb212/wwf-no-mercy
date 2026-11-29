#include "common.h"

s32 func_8003B1D0(void *);
void func_800E4BA4_ovl1(void);
void func_800E4BC8_ovl1(void);
void func_800E4BEC_ovl1(void);
extern u8 D_800457B4;
extern u8 D_80104B60[];
extern s32 D_80104BC8;

s32 func_800E52A0_ovl1(void) {
    func_800E4BA4_ovl1();
    D_80104BC8 = func_8003B1D0(D_80104B60);
    func_800E4BEC_ovl1();
    D_800457B4 = 0xFF;
    func_800E4BC8_ovl1();
    return D_80104BC8;
}
