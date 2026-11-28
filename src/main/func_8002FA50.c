#include "common.h"

s32 func_8002F9D0(u8 *, s32);
u32 func_8002FC40(s32, s32, void *);
s32 bcopy(u8 *, s32, s32);
s32 func_80036CD0(s32, s32, s32);
s32 func_80037290(s32, u8 *);
s32 func_80037394();
s32 func_80037400();
s32 func_80037430(u32);
extern s32 D_80054AE0;
extern u8 D_800A8758;
extern u8 D_800A9C30[];
extern s32 D_800A9C6C;

u32 func_8002FA50(s32 arg0, s32 arg1, u16 arg2, s32 arg3) {
    s32 sp10[2];
    s32 retries = 2;
    s32 r;
    u32 res;
    u8 *p;
    u8 *q;
    s32 i;

    func_80037394();
    do {
        p = D_800A9C30;
        if (D_800A8758 != 0xB || D_80054AE0 != arg1) {
            D_800A8758 = 0xB;
            D_80054AE0 = arg1;
            for (i = 0; i < arg1; i++) {
                *p++ = 0;
            }
            D_800A9C6C = 1;
            p[0] = 0xFF;
            p[1] = 3;
            p[2] = 3;
            p[3] = 0xB;
            p[8] = 0xFF;
            p[9] = 0xFE;
        } else {
            p = D_800A9C30 + arg1;
        }
        p[4] = arg2 >> 3;
        p[5] = func_80037430(arg2) | (arg2 << 5);
        func_80037290(1, D_800A9C30);
        func_80036CD0(arg0, 0, 1);
        func_80037290(0, D_800A9C30);
        func_80036CD0(arg0, 0, 1);
        res = (p[2] & 0xC0) >> 4;
        if (res == 0) {
            q = p + 6;
            r = func_8002F9D0(q, 2);
            if ((r & 0xFF) != p[8]) {
                res = func_8002FC40(arg0, arg1, sp10);
                if (res != 0) {
                    break;
                }
                res = 4;
            } else {
                bcopy(q, arg3, 2);
            }
        } else {
            res = 1;
        }
    } while (res == 4 && retries-- >= 0);
    func_80037400();
    return res;
}
