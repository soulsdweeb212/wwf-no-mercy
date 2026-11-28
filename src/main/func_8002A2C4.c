#include "common.h"

s32 func_8002A2C4(u8 *obj, u8 *p) {
    s32 a, b;
    a = *p++ << 8;
    a += *p++;
    b = *p++ << 8;
    b += *p++;
    *(s16 *)(obj + 0xA2) = 1;
    *(s32 *)(obj + 0x38) = *(s32 *)(obj + 0x8C) + b;
    b = *p++ << 8;
    b += *p++;
    *(s16 *)(obj + 0xA4) = 1;
    *(s32 *)(obj + 0x34) = *(s32 *)(obj + 0x88) + b;
    return *(s32 *)(obj + 0x80) + a;
}
