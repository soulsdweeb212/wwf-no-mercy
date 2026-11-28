#include "common.h"

u8 *func_8002A268(u8 *a0, u8 *a1) {
    s32 v = *a1;
    a1++;
    if (v >= 0x80) {
        v &= 0x7F;
        v <<= 8;
        v |= *a1;
        a1++;
    }
    *(s32 *)(a0 + 0x84) = *(s32 *)(*(u8 **)(a0 + 0x74) + 0x1C) + v * 6;
    return a1;
}
