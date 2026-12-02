#include "common.h"

/* Originally func_8003B440 (its address name in decompdecomp's split assembly); the name __osPfsSelectBank comes from decompdecomp's symbol list. */

extern s32 __osContRamWrite(s32, s32, s32, void *, s32);
typedef struct { u8 pad[4]; s32 a; s32 b; u8 pad2[0x59]; s8 f; } O440;
void __osPfsSelectBank(O440 *o, s8 v) {
    s8 buf[32];
    s32 i;
    for (i = 31; i >= 0; i--) {
        buf[i] = v;
    }
    if (__osContRamWrite(o->a, o->b, 0x400, buf, 0) == 0) {
        o->f = v;
    }
}
