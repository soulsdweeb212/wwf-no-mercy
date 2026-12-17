#include "common.h"

s32 func_800DBE60(s32 *, s32 *);
extern s32 D_801531A4;
extern s16 D_801532B0;
extern s16 D_801532B2;

void func_800DB9D0(s32 *arg0) {
    s32 sp10;

    if (D_801532B2 >= 0) {
        D_801532B0 = 1;
        sp10 = *arg0;
        func_800DBE60(&sp10, &D_801531A4);
        *arg0 = sp10;
    }
}
