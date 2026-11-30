#include "common.h"

s32 func_80109238_ovl3(void *);
s32 func_8010ABD8_ovl3(s32, s32, s32);
extern s32 D_800A9478;

void func_801092CC_ovl3(void) {
    s32 var_s0;
    void *var_s1;

    var_s0 = 1;
    var_s1 = ((s8 *)&D_800A9478 + 0x138);
    do {
        func_8010ABD8_ovl3(var_s0, -1, -1);
        func_80109238_ovl3(var_s1);
        var_s0 += 1;
        var_s1 += 0xC;
    } while (var_s0 < 0x32);
}