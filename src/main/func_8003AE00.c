#include "common.h"

typedef struct { s32 a; u16 b; s32 pad[5]; } T8003;
typedef struct { s32 f0; s32 f4; s32 f8; u8 pad[0x44]; s32 f50; u8 pad2[8]; s32 f5C; u8 pad3[5]; u8 f65; } S8003;
s32 __osPfsGetStatus(s32, s32);
s32 __osPfsSelectBank(void *, s32);
s32 __osCheckId(void *);
s32 __osContRamRead(s32, s32, s32, T8003 *);

s32 func_8003AE00(S8003 *arg0, s32 *arg1, s32 *arg2) {
    T8003 t;
    s32 i;
    s32 cnt = 0;
    s32 r;
    if (!(arg0->f0 & 1)) {
        return 5;
    }
    r = __osCheckId(arg0);
    if (r != 0) return r;
    if (arg0->f65 != 0) {
        r = __osPfsSelectBank(arg0, 0);
        if (r != 0) return r;
    }
    for (i = 0; i < arg0->f50; i++) {
        r = __osContRamRead(arg0->f4, arg0->f8, (u16)(arg0->f5C + i), &t);
        if (r != 0) return r;
        if (t.b != 0) {
            cnt += t.a != 0;
        }
    }
    *arg2 = cnt;
    *arg1 = arg0->f50;
    return __osPfsGetStatus(arg0->f4, arg0->f8);
}
