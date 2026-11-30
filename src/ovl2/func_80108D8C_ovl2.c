#include "common.h"

s32 func_80036110(void);
void func_800E1DA8_ovl1(s32, s32);
extern s32 D_80133B8C;

void func_80108D8C_ovl2(void) {
    s32 r;

    do {
        r = func_80036110() % 5;
    } while ((D_80133B8C >> r) & 1);
    D_80133B8C |= 1 << r;
    func_800E1DA8_ovl1(1, r + 4);
}
