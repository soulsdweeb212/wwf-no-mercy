#include "common.h"

extern s32 D_800A4038[];
extern s32 D_80106450;
extern s32 D_80106454;
extern s32 D_80106458;
extern s32 D_8010645C;
extern u8 D_801257DC[];
extern s32 D_80125830[];
extern s32 D_80133B94;

void func_801099A8_ovl2(void) {
    s32 k = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (D_800A4038[D_80133B94] == D_80125830[i * 2]) {
            k = D_80125830[i * 2 + 1];
            break;
        }
    }
    D_80106450 = D_801257DC[k];
    D_80106458 = 0x1E;
    D_8010645C = D_80106454 = -1;
}
