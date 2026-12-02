#include "common.h"

extern s32 D_80083FD8;
extern s16 D_80083FDC;
extern s16 D_80083FE0;
extern s16 D_80083FE2;

void func_8001F1C4(s16 arg0) {
    D_80083FDC = 1;
    D_80083FD8 = 0;
    D_80083FE0 = arg0;
    D_80083FE2 = 2;
}
