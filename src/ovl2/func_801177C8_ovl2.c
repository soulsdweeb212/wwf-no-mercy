#include "common.h"

extern s16 D_8014B650[6];
extern s16 D_8014B65C[3];
extern s16 D_8014B662[6];
extern s16 D_8014B66E[3];

void func_801177C8_ovl2(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_8014B650[i] = 0;
        D_8014B662[i] = i;
    }
    for (i = 0; i < 3; i++) {
        D_8014B65C[i] = 0;
        D_8014B66E[i] = i;
    }
}
