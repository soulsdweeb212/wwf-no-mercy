#include "common.h"

typedef struct { u8 b[6]; } S6;
typedef struct { s16 h; s8 c; u8 d; } Out;
extern S6 D_800A9C30[];
extern s32 __osContRamWrite(s32, s32, s32, void *, s32);

u16 func_8003B4B0(u8 *p, s32 n) {
    s32 i;
    s32 sum = 0;
    for (i = 0; i < n; i++) {
        sum += *p++;
    }
    return sum;
}

s32 func_8003B4E4(u16 *p, u16 *a, u16 *b) {
    u16 *e = p + 14;
    *b = 0;
    *a = 0;
    do {
        u16 v = *p;
        *a += v;
        p++;
        *b += ~v;
    } while (p < e);
    return 0;
}

typedef struct { u8 pad[4]; s32 a; s32 b; u8 pad2[0x51]; s8 f; } O440;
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

void func_8003B3B4(s32 n, Out *out) {
    S6 *src = D_800A9C30;
    S6 tmp;
    s32 i;
    for (i = 0; i < n; i++) {
        src = (S6 *)((u8 *)src + 1);
    }
    tmp = *src;
    out->d = (tmp.b[1] & 0xC0) >> 4;
    if (out->d == 0) {
        out->h = tmp.b[3] | (tmp.b[4] << 8);
        out->c = tmp.b[5];
    }
}
