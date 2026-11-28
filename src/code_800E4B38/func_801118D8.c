#include "common.h"

s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);
s32 func_801118D8(u8 *a) {
    s32 r = func_80110D7C(a, 1);
    if (r != 0) {
        r = 0;
    } else {
        r = func_80111918(*(void **)(a + 0x2C), 1) != 0;
    }
    return r;
}
