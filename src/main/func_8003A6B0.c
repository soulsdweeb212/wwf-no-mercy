#include "common.h"

typedef struct { s32 a; u16 b; u16 c; s32 e; s32 d; } T;
s32 __osCheckId(void *);
s32 __osPfsSelectBank(void *, s32);
s32 __osContRamRead(s32, s32, s32, T *);
s32 __osPfsRWInode(void *, u16 *, s32, s32);
s32 __osPfsGetStatus(s32, s32);
void bcopy(void *, void *, s32);
s32 func_8003A6B0(s32 *arg0, s32 arg1, s32 *arg2) {
    u16 sp10[128];
    T sp110;
    u8 sp120[16];
    s32 r;
    s32 n;
    u32 cur;
    s32 prev;
    u32 v;
    u32 hi;
    if ((arg1 >= arg0[0x50 / 4]) | (arg1 < 0)) return 5;
    if (!(arg0[0] & 1)) return 5;
    r = __osCheckId(arg0);
    if (r) return r;
    if (*((u8 *)arg0 + 0x65)) {
        r = __osPfsSelectBank(arg0, 0);
        if (r) return r;
    }
    r = __osContRamRead(arg0[1], arg0[2], (u16)(arg0[0x5C / 4] + arg1), &sp110);
    if (r) return r;
    if (sp110.b == 0) return 5;
    n = 0;
    if (sp110.a == 0) return 5;
    cur = sp110.c;
    prev = 0xFF;
    while (1) {
        v = cur & 0xFFFF;
        if ((s32)v < arg0[0x60 / 4]) break;
        hi = v >> 8;
        if ((hi & 0xFF) != prev) {
            prev = hi;
            r = __osPfsRWInode(arg0, sp10, 0, hi & 0xFF);
            if (r) return r;
        }
        cur = sp10[cur & 0xFF];
        n++;
    }
    if (v != 1) return 3;
    arg2[0] = n << 8;
    *(u16 *)(arg2 + 2) = sp110.b;
    arg2[1] = sp110.a;
    bcopy(sp120, (u8 *)arg2 + 0xE, 0x10);
    bcopy(&sp110.d, (u8 *)arg2 + 0xA, 4);
    return __osPfsGetStatus(arg0[1], arg0[2]);
}
