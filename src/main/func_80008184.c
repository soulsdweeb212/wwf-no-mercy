#include "common.h"

extern u8 D_80067C60[];
void *func_80008110(s32, s32);
void bzero(void *, s32);

void func_80008214(u8 *p);

s32 func_80008228(u8 *p, s32 unused);

u8 *func_80008274(u8 *p);

u8 *func_80008184(s32 a, s32 b) {
    u8 *r;
    if (a == 0 || b == 0) return 0;
    r = func_80008110(a, b);
    if (r == 0) return 0;
    if (*(s32 *)(r + 0x50) == 0) {
        *(s32 *)(r + 0x50) = a;
        *(s32 *)(r + 0x54) = b;
        bzero(r, 0x50);
        *r = 0xFF;
    }
    return r;
}
