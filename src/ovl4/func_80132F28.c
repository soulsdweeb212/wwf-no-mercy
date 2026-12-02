#include "common.h"

s32 func_80132F28(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    temp_a0 = arg0 & 0xF00;
    var_v1 = temp_a0 == 0x800;
    if (temp_a0 == 0x900) {
        var_v1 = 2;
    }
    if (temp_a0 == 0x100) {
        var_v1 = 3;
    }
    if (temp_a0 == 0x500) {
        var_v1 = 4;
    }
    if (temp_a0 == 0x400) {
        var_v1 = 5;
    }
    if (temp_a0 == 0x600) {
        var_v1 = 6;
    }
    if (temp_a0 == 0x200) {
        var_v1 = 7;
    }
    if (temp_a0 == 0xA00) {
        var_v1 = 8;
    }
    return var_v1;
}
