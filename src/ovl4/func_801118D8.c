#include "common.h"

s32 func_80110D7C(void *, s32);
s32 func_80111918(void *, s32);
s32 func_801118D8(u8 *a) {
    s32 r = func_80110D7C(a, 1);
    if (r != 0) {
        r = 0;
    } else {
#ifdef TARGET_PC /* on PC, the field holds a 4-byte handle */
        r = func_80111918(SLOT_PTR(void, *(u32 *)(a + 0x2C)), 1) != 0;
#else
        r = func_80111918(*(void **)(a + 0x2C), 1) != 0;
#endif
    }
    return r;
}
