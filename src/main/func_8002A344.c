#include "common.h"

s32 func_8002A2BC(s32 a, s32 b) {
    return b + 1;
}

s32 func_8002A2C4(u8 *obj, u8 *p) {
    s32 a, b, c;
    a = *p++ << 8;
    a += *p++;
    b = *p++ << 8;
    b += *p++;
    *(s16 *)(obj + 0xA2) = 1;
    *(s32 *)(obj + 0x38) = *(s32 *)(obj + 0x8C) + b;
    c = *p++ << 8;
    c += *p++;
    *(s16 *)(obj + 0xA4) = 1;
    *(s32 *)(obj + 0x34) = *(s32 *)(obj + 0x88) + c;
    return *(s32 *)(obj + 0x80) + a;
}

s8 func_800293DC(u8);

u8 *func_8002A344(u8 *obj, u8 *p) {
    s8 v = func_800293DC(*p++);
    *(s8 *)(obj + 0xB9) = v;
    *(s8 *)(obj + 0xB9) = v + *p++;
    return p;
}

u8 *func_8002A394(u8 *obj, u8 *p) {
    s8 v = func_800293DC(*p++);
    *(s8 *)(obj + 0xBC) = v;
    *(s8 *)(obj + 0xBC) = v + *p++;
    return p;
}
