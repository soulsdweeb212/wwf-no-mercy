#include "common.h"

u32 func_8000A6DC();
u32 func_8000A758(s32);

s32 func_8000ADFC(s32 arg0) {
    u32 val;

    if (arg0 & 0x1000) {
        val = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        val = func_8000A6DC() >> 8;
    }
    return val & 0xFF;
}
