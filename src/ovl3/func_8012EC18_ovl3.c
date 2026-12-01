#include "common.h"

extern u8 D_800A9468[];
extern u8 D_8015834C[];

void func_800E2CAC_ovl1(void);

void func_8012EC18_ovl3(void) {
    s32 i;

    for (i = 0; i < 7; i++) {
        D_800A9468[i] = D_8015834C[i];
    }
    func_800E2CAC_ovl1();
}
