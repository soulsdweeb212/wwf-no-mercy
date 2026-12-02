#include "common.h"

s32 func_80132F28(s32 arg0) {
    s32 dir;
    s32 ret;

    dir = arg0 & 0xF00;
    ret = dir == 0x800;
    if (dir == 0x900) {
        ret = 2;
    }
    if (dir == 0x100) {
        ret = 3;
    }
    if (dir == 0x500) {
        ret = 4;
    }
    if (dir == 0x400) {
        ret = 5;
    }
    if (dir == 0x600) {
        ret = 6;
    }
    if (dir == 0x200) {
        ret = 7;
    }
    if (dir == 0xA00) {
        ret = 8;
    }
    return ret;
}
