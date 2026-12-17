#include "common.h"

s32 osPfsAllocateFile(s32 *, s32, s32, s32 *, s32 *, s32, s32 *);
extern s32 D_800F5E54;
extern s32 D_800F5E64;
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;

void func_800E54D8_ovl1(void) {
    D_80104BC8 = osPfsAllocateFile(&D_80104B60, 0x3738, 0x4E573445, &D_800F5E54, &D_800F5E64, 0x2300, &D_80104BCC);
}
