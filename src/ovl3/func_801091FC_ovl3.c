#include "common.h"

extern s32 D_800457AC;
extern s16 D_800BD4D0[];
extern u8 D_800A9358[];

void func_801091FC_ovl3(void) {
    s32 i;

    D_800457AC = 0;
    for (i = 0; i < 0x65; i++) {
        D_800BD4D0[i] = 0;
        D_800A9358[i] = 0;
    }
}
