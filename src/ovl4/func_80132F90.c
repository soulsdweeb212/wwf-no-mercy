#include "common.h"

s32 func_80132F90(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    temp_a0 = arg0 & 0xF00;
    var_v1 = -(temp_a0 != 0x900);
    if (temp_a0 == 0x500) {
        var_v1 = 1;
    }
    if (temp_a0 == 0x600) {
        var_v1 = 2;
    }
    if (temp_a0 == 0xA00) {
        var_v1 = 3;
    }
    return var_v1;
}
