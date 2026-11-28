#include "common.h"

u8 *func_8002A260(void *a0, u8 *a1) {
    return a1 + 2;
}

u8 *func_8002A268(u8 *a0, u8 *a1) {
    u32 v = *a1++;
    if (v >= 0x80) {
        v = ((v & 0x7F) << 8) | *a1++;
    }
    *(s32 *)(a0 + 0x84) = *(s32 *)(*(u8 **)(a0 + 0x74) + 0x1C) + v * 6;
    return a1;
}

u8 *func_8002A244(u8 *a0, u8 *a1) {
    a0[0xBE] = 0xFF;
    a0[0xBD] = *a1 >> 1;
    return a1 + 1;
}

u8 *func_8002A230(u8 *a0, u8 *a1) {
    a0[0xD2] = 0;
    a0[0xD3] = *a1;
    return a1 + 1;
}
