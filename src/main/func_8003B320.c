#include "common.h"

typedef struct { u8 a, b, c, d, e, f; } P6;
typedef union { P6 q; s64 al[2]; } W;
extern u8 D_800A8758;
extern s32 D_800A9C6C;

void func_8003B320(s32 arg0, u8 arg1) {
    W w;
    s32 *flag = &D_800A9C6C;
    u8 *p = (u8 *)flag - 0x3C;
    s32 i = 0;
    D_800A8758 = 0xFE;
    *flag = 1;
    w.q.a = 1;
    w.q.b = 3;
    w.q.c = arg1;
    w.q.d = 0xFF;
    w.q.e = 0xFF;
    w.q.f = 0xFF;
    if (arg0 > 0) {
        do {
            *p++ = 0;
            i++;
        } while (i < arg0);
    }
    *(P6 *)p = w.q;
    p[6] = 0xFE;
}
