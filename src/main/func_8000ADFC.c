#include "common.h"

u32 func_8000A6DC();
u32 func_8000A758(s32);

s32 func_8000ADFC(s32 arg0) {
    u32 var_v0;

    if (arg0 & 0x1000) {
        var_v0 = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        var_v0 = func_8000A6DC() >> 8;
    }
    return var_v0 & 0xFF;
}
