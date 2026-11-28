#include "common.h"

s32 func_8002A2BC(s32 a, s32 b);

s32 func_8002A2C4(u8 *obj, u8 *p);

s8 func_800293DC(u8);

u8 *func_8002A344(u8 *obj, u8 *p) {
    s8 v = func_800293DC(*p++);
    *(s8 *)(obj + 0xB9) = v;
    *(s8 *)(obj + 0xB9) = v + *p++;
    return p;
}

