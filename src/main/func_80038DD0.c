#include "common.h"

typedef struct { s32 pad0; s32 a; s32 b; } S38DD0;
s32 func_80038BD0(s32, void *, s32);
s32 __osPfsGetStatus(s32, s32);
s32 __osContRamRead(s32, s32, s32, u8 *);

s32 func_80038DD0(S38DD0 *arg0, u8 *arg1) {
    u8 buf[32];
    s32 i;
    s32 ret;

    if ((__osContRamRead(arg0->a, arg0->b, 0x400, buf) == 2 || buf[31] != 0x84) &&
        (ret = func_80038BD0(arg0->a, arg0, arg0->b)) != 0) {
        return ret;
    }
    ret = __osContRamRead(arg0->a, arg0->b, 0x580, buf);
    if (ret == 0) {
        ret = __osPfsGetStatus(arg0->a, arg0->b);
        if (ret != 0) {
            return ret;
        }
        *arg1 = buf[0];
        for (i = 1; i < 32; i++) {
            *arg1 |= buf[i];
        }
        *arg1 &= 0x44;
        *arg1 |= buf[31];
        if (!(*arg1 & 0x80)) {
            ret = 0xC;
        } else if (*arg1 & 0x40) {
            ret = 0xD;
        }
    } else if (ret == 2) {
        ret = 4;
    }
    return ret;
}
