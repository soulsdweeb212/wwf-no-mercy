#include "common.h"

s32 func_80009654(s32 a0, s32 a1) {
    s32 m = 1;
    a0 = a0 / 10;
    while (a0 > 0) {
        m *= 10;
        a0 = a0 / 10;
    }
    if ((a1 & 0x8C0) == 0x80 && m == 1) {
        m = 10;
    }
    return m;
}
