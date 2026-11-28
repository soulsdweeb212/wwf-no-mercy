#include "common.h"

typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x50]; s32 f5C; s32 f60; u8 f64; u8 f65; } S39;
extern int bzero(u8 *, int);
extern s32 func_8003A1FC(S39 *, u8 *, u8, u32, u16 *);
extern s32 func_8003A850(S39 *, s32, s32, s32, s32, s32 *);
extern s32 __osPfsSelectBank(S39 *, int);
extern s32 __osPfsRWInode(S39 *, u8 *, int, u32);
extern s32 __osContRamRead(s32, s32, s32, u8 *);
extern s32 __osContRamWrite(s32, s32, s32, u8 *, s32);

s32 func_8003A050(S39 *arg0, u16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    u8 sp18[0x100];
    u8 sp118[0x20];
    s32 sp138;
    u16 sp13C;
    s32 r;
    u8 s3, s2;
    u32 s0;
    if (arg1 == 0 || arg2 == 0) return 5;
    r = func_8003A850(arg0, arg1, arg2, arg3, arg4, &sp138);
    if (r != 0) return r;
    if (arg0->f65 != 0) {
        r = __osPfsSelectBank(arg0, 0);
        if (r != 0) return r;
    }
    r = __osContRamRead(arg0->f4, arg0->f8, (arg0->f5C + sp138) & 0xFFFF, sp118);
    if (r != 0) return r;
    s3 = sp118[6];
    s2 = sp118[7];
    s0 = s3;
    if (s0 < arg0->f64) {
        do {
            r = __osPfsRWInode(arg0, sp18, 0, s0);
            if (r != 0) return r;
            r = func_8003A1FC(arg0, sp18, s2, s0, &sp13C);
            if (r != 0) return r;
            r = __osPfsRWInode(arg0, sp18, 1, s0);
            if (r != 0) return r;
            if (sp13C == 1) break;
            s3 = *(u8 *)&sp13C;
            s2 = *((u8 *)&sp13C + 1);
            s0 = s3;
        } while (s0 < arg0->f64);
        if (s3 < arg0->f64) {
            bzero(sp118, 0x20);
            return __osContRamWrite(arg0->f4, arg0->f8, (arg0->f5C + sp138) & 0xFFFF, sp118, 0);
        }
    }
    return 3;
}
