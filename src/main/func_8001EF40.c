#include "common.h"

s32 func_8000D3F8(s32 *, s32 *);
extern s32 D_800771D0;
extern s32 D_80077C20;
extern s32 D_80077EC0;

void func_8001EF40(void) {
    s32 *var_s1;
    s32 *var_s0;
    unsigned var_s2;

    if (D_80077EC0) {
        register var_s2 = 0;
        register var_s1 = &D_80077C20;
        register var_s0 = &D_800771D0;
        do {
            func_8000D3F8(var_s0, var_s1);
            var_s1 += 0x34;
            var_s2 += 1;
            var_s0 += 0xDC;
        } while (0xCU > var_s2);
    }
}
