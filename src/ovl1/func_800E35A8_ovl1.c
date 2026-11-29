#include "common.h"

u8 *func_800E35A8_ovl1(u8 *arg0, s32 arg1) {
    if (arg1 < 0) {
        arg1 = *(u16 *)(arg0 + 0x30);
    }
    if (arg1 == 0) {
        return arg0;
    }
    if (arg1 >= 7) {
        return arg0 + 0x28;
    }
    return arg0 + (arg1 * 8 - 8);
}
