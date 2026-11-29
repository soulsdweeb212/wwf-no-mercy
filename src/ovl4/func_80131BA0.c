#include "common.h"

extern u32 D_80162A7C;
extern void func_8012EE14(s32, s32, s32);

s32 func_80131BA0(void) {
    if (D_80162A7C & 2) return 1;
    return 0;
}

