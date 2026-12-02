#include "common.h"

s32 func_80132F90(s32 arg0) {
    s32 dir;
    s32 ret;

    dir = arg0 & 0xF00;
    ret = -(dir != 0x900);
    if (dir == 0x500) {
        ret = 1;
    }
    if (dir == 0x600) {
        ret = 2;
    }
    if (dir == 0xA00) {
        ret = 3;
    }
    return ret;
}
