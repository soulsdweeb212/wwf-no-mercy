#include "common.h"

u32 func_80003E90(s32 arg0) {
    s32 var_v0;

    var_v0 = arg0 & 0x3FF;
    if (var_v0 < 0) {
        var_v0 += 0x7F;
    }
    return (u32) var_v0 >> 7;
}
