#include "common.h"

extern u32 D_80159350;
extern u32 D_80159354;
extern s16 D_80159358[32];
s32 func_80036110(void);
s32 func_8012E07C(void);

void func_8012DF70(s32 n) {
    s32 i;

    D_80159350 = func_80036110();
    for (i = 0; i < n; i++) {
        func_80036110();
    }
    D_80159354 = func_80036110() | 1;
    for (i = 0; i < 32; i++) {
        D_80159358[i] = func_8012E07C();
    }
}
