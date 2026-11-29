#include "common.h"

extern s8 D_8014DB28[];
s32 func_80132FCC(s32 arg0) {
    if (arg0 & 0x800) return 1;
    if (arg0 & 0x400) return 2;
    return -((arg0 & 0x300) != 0) & 3;
}
