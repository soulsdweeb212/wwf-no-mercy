#include "common.h"

extern u8 D_80067C60[];
void *func_80008110(s32, s32);
void bzero(void *, s32);

void func_80008214(u8 *p);

s32 func_80008228(u8 *p, s32 unused) {
    u8 *q = D_80067C60;
    s32 i = 0;
    do {
        if (p[1] == q[1] && p[0] == q[0]) return i;
        q += 2;
        i += 2;
    } while (q[0] != 0);
    return -1;
}


