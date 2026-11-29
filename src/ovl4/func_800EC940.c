#include "common.h"

extern u8 D_8009FDEC[];

void func_800EC940(s32 arg0) {
    s16 *var_a0;
    s16 *var_a1;
    s16 *var_a2;
    s32 var_a3;
    u8 *temp_v1;
    u8 *p2;
    u8 *p1;

    var_a3 = 0;
    temp_v1 = D_8009FDEC + 0xC;
    arg0 *= 8;
    p2 = temp_v1 + 0x40;
    var_a2 = (s16 *)(arg0 + p2);
    p1 = temp_v1 + 0x20;
    var_a1 = (s16 *)(arg0 + p1);
    var_a0 = (s16 *)(arg0 + temp_v1);
    do {
        *var_a0 = 0;
        *var_a1 = 0;
        *var_a2 = 0;
        var_a2++;
        var_a1++;
        var_a3++;
        var_a0++;
    } while (var_a3 < 4);
}
