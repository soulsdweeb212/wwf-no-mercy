#include "common.h"

extern u8 D_8007AC58;
extern s8 D_8007D78C;

void func_8001B158(void) {
    s32 var_a0;
    u8 *var_v1;

    var_a0 = 0;
    var_v1 = &D_8007AC58;
    do {
        var_a0 += 1;
        *var_v1 |= 0x80;
        var_v1 += 0xDC;
    } while (var_a0 < 4);
    D_8007D78C = 2;
}
