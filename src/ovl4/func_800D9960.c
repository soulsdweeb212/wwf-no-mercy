#include "common.h"

s32 func_800D9990();
extern s32 D_80151EF0;

void func_800D9960(void) {
    do {
        D_80151EF0 = 0;
        func_800D9990();
    } while (D_80151EF0 != 0);
}
