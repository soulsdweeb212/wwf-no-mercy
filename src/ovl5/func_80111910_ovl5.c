#include "common.h"

u8 *func_8000A888(s32, s32);
s32 func_8003D7C0(u8 *);
void bcopy(void *, void *, s32);

u8 *func_80111910_ovl5(s32 arg0, s32 arg1, u8 *arg2) {
    u8 *p = func_8000A888(arg0, arg1);

    bcopy(p, arg2, func_8003D7C0(func_8000A888(arg0, arg1)) + 1);
    return arg2;
}
