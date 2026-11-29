#include "common.h"

s32 func_800ECE78_ovl1();
extern u8 *D_800F6134;

s32 func_800E35E4_ovl1(s32 arg0) {
    s32 i;
    u8 *p;

    for (i = 0, p = D_800F6134 + 0x6E84; i < 0xF; i++, p += 0xE) {
        if (*p == arg0) {
            return 0x10;
        }
    }
    if (D_800F6134[0x6F91] == arg0) {
        return 1;
    }
    return (func_800ECE78_ovl1() == arg0) * 2;
}
