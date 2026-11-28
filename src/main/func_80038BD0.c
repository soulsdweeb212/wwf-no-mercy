#include "common.h"

s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, s32, s32);
s32 func_80037920(void *, u64, u64, void *, void *);
s32 __osPfsGetStatus(s32, s32);
s32 __osContRamRead(s32, s32, s32, void *);
s32 __osContRamWrite(s32, s32, s32, void *, s32);
extern char D_8009FE70[];
extern char D_800A8738[];
extern char D_800A98C8[];

s32 func_80038BD0(s32 arg0, s32 *arg1, s32 arg2) {
    u8 buf[32];
    s32 r;
    s32 i;
    u8 c;

    arg1[0] = 0;
    c = 0xFE;
    for (i = 31; i >= 0; i--) buf[i] = c;
    r = __osContRamWrite(arg0, arg2, 0x400, buf, 0);
    if (r == 2) {
        r = __osContRamWrite(arg0, arg2, 0x400, buf, 0);
    }
    if (r != 0) return r;
    r = __osContRamRead(arg0, arg2, 0x400, buf);
    if (r == 2) r = 4;
    if (r != 0) return r;
    if (buf[31] == 0xFE) return 0xB;
    c = 0x84;
    for (i = 31; i >= 0; i--) buf[i] = c;
    r = __osContRamWrite(arg0, arg2, 0x400, buf, 0);
    if (r == 2) r = 4;
    if (r != 0) return r;
    r = __osContRamRead(arg0, arg2, 0x400, buf);
    if (r == 2) r = 4;
    if (r != 0) return r;
    if (buf[31] != 0x84) return 0xB;
    r = __osPfsGetStatus(arg0, arg2);
    if (r != 0) return r;
    func_80036B60(D_800A98C8, D_8009FE70, 1);
    func_80037920(D_800A8738, 0x895440, 0, D_800A98C8, D_8009FE70);
    func_80036CD0(D_800A98C8, 0, 1);
    arg1[0] = 0x10;
    ((u8 *)arg1)[0x65] = 0x84;
    ((u8 *)arg1)[0x64] = 0xFF;
    arg1[1] = arg0;
    arg1[2] = arg2;
    arg1[0x13] = 0xFF;
    arg1[0x14] = 0xFF;
    return 0;
}
