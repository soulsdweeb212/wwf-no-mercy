#include "common.h"

/* Originally func_8003C130 (its address name in decompdecomp's split assembly); the name __osContRamWrite comes from decompdecomp's symbol list. */

extern s32 bcopy();
extern s32 func_80036CD0();
extern s32 func_80037290();
extern s32 func_80037394();
extern s32 func_80037400();
extern s32 func_80037430();
extern s32 func_8003749C();
extern u32 __osPfsGetStatus();
extern s32 D_80054AE0;
extern u8 D_800A8758;
extern u8 D_800A9C30[];
extern s32 D_800A9C6C;

u32 __osContRamWrite(s32 arg0, s32 arg1, u16 arg2, s32 arg3, s32 arg4) {
    s32 retries = 2;
    s32 r;
    u32 res;
    u8 *p;
    s32 i;

    if (((arg4 != 1) & (arg2 < 7)) && arg2 != 0) return 0;
    func_80037394();
    do {
        p = D_800A9C30;
        if (D_800A8758 != 3 || D_80054AE0 != arg1) {
            D_800A8758 = 3;
            D_80054AE0 = arg1;
            for (i = 0; i < arg1; i++) {
                *p++ = 0;
            }
            D_800A9C6C = 1;
            p[0] = 0xFF;
            p[1] = 0x23;
            p[2] = 1;
            p[3] = 3;
            p[0x26] = 0xFF;
            p[0x27] = 0xFE;
        } else {
            p = D_800A9C30 + arg1;
        }
        p[4] = arg2 >> 3;
        p[5] = func_80037430(arg2) | (arg2 << 5);
        bcopy(arg3, p + 6, 0x20);
        func_80037290(1, D_800A9C30);
        r = func_8003749C(arg3);
        func_80036CD0(arg0, 0, 1);
        func_80037290(0, D_800A9C30);
        func_80036CD0(arg0, 0, 1);
        res = (p[2] & 0xC0) >> 4;
        if (res == 0) {
            if ((r & 0xFF) != p[0x26]) {
                res = __osPfsGetStatus(arg0, arg1);
                if (res != 0) {
                    break;
                }
                res = 4;
            }
        } else {
            res = 1;
        }
    } while (res == 4 && retries-- >= 0);
    func_80037400();
    return res;
}
