#include "common.h"

/* Originally func_8003BB44 (its address name in decompdecomp's split assembly); the name __osCheckId comes from decompdecomp's symbol list. */

s32 __osPfsSelectBank(void *, s32);
s32 __osContRamRead(s32, s32, s32, void *);
s32 func_80036600(void *, void *, s32);

s32 __osCheckId(u8 *arg0) {
    u8 buf[0x20];
    s32 r;
    if (arg0[0x65] != 0) {
        r = __osPfsSelectBank(arg0, 0);
        if (r == 2) {
            r = __osPfsSelectBank(arg0, 0);
        }
        if (r != 0) return r;
    }
    r = __osContRamRead(*(s32 *)(arg0 + 4), *(s32 *)(arg0 + 8), 1, buf);
    if (r != 0) {
        if (r != 2) return r;
        r = __osContRamRead(*(s32 *)(arg0 + 4), *(s32 *)(arg0 + 8), 1, buf);
        if (r != 0) return r;
    }
    return (func_80036600(arg0 + 0xC, buf, 0x20) != 0) * 2;
}
