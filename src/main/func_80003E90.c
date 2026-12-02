#include "common.h"

u32 func_80003E90(s32 arg0) {
    s32 val;

    val = arg0 & 0x3FF;
    if (val < 0) {
        val += 0x7F;
    }
    return (u32) val >> 7;
}
