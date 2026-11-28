#include "common.h"

typedef struct { u8 b[6]; } S6;
typedef struct { s16 h; s8 c; u8 d; } Out;
extern S6 D_800A9C30[];
extern s32 __osContRamWrite(s32, s32, s32, void *, s32);

u16 func_8003B4B0(u8 *p, s32 n);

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

