#include "common.h"

u8 *func_8002A268(u8 *a0, u8 *a1);

u8 *func_8002A244(u8 *a0, u8 *a1) {
    u8 v = *a1;
    a0[0xBE] = 0xFF;
    a0[0xBD] = v >> 1;
    return a1 + 1;
}

