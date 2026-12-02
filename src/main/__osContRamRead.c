#include "common.h"

/* Originally func_8003BF40 (its address name in decompdecomp's split assembly); the name __osContRamRead comes from decompdecomp's symbol list. */

extern s32 D_80054AE0;
extern u8 D_800A8758;
extern u8 D_800A9C30[];
extern s32 D_800A9C6C;
void bcopy(u8 *, s32, s32);
void func_80036CD0(s32, s32, s32);
void func_80037290(s32, u8 *);
void func_80037394();
void func_80037400();
s32 func_80037430(u32);
s32 func_8003749C(u8 *);
s32 __osPfsGetStatus(s32, s32);

s32 __osContRamRead(s32 arg0, s32 arg1, u16 arg2, s32 arg3) {
    s32 retries = 2;
    s32 res;
    u8 *buf;
    u8 *q;
    s32 i;

    func_80037394();
    do {
        buf = D_800A9C30;
        if (D_800A8758 != 2 || D_80054AE0 != arg1) {
            D_800A8758 = 2;
            D_80054AE0 = arg1;
            for (i = 0; i < arg1; i++) {
                *buf++ = 0;
            }
            D_800A9C6C = 1;
            buf[0] = 0xFF;
            buf[1] = 3;
            buf[2] = 0x21;
            buf[3] = 2;
            buf[0x26] = 0xFF;
            buf[0x27] = 0xFE;
        } else {
            buf = D_800A9C30 + arg1;
        }
        buf[4] = arg2 >> 3;
        buf[5] = func_80037430(arg2) | (arg2 << 5);
        func_80037290(1, D_800A9C30);
        func_80036CD0(arg0, 0, 1);
        func_80037290(0, D_800A9C30);
        func_80036CD0(arg0, 0, 1);
        res = (buf[2] & 0xC0) >> 4;
        if (res == 0) {
            q = buf + 6;
            if ((func_8003749C(q) & 0xFF) != buf[0x26]) {
                res = __osPfsGetStatus(arg0, arg1);
                if (res != 0) {
                    break;
                }
                res = 4;
            } else {
                bcopy(q, arg3, 0x20);
            }
        } else {
            res = 1;
        }
    } while (res == 4 && retries-- >= 0);
    func_80037400();
    return res;
}
