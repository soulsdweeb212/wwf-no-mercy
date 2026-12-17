#include "common.h"

s32 func_80034440(s32, s32);
s32 osPfsReadWriteFile(s32 *, s32, s32, s32, s32, s32);
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;
extern s32 D_80104BD0;

void func_800E547C_ovl1(void) {
    func_80034440(D_80104BD0, 0x2300);
    D_80104BC8 = osPfsReadWriteFile(&D_80104B60, D_80104BCC, 1, 0, 0x2300, D_80104BD0);
}
