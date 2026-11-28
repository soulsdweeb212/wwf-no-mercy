#include "common.h"

s32 func_80008350(s32 n, u8 *buf, s32 *pos) {
    s32 p = *pos;
    u8 *b = buf + p / 8;
    u32 w;
    w = b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24);
    *pos = p + n;
    return (w >> (p & 7)) & ((1 << n) - 1);
}

void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
s32 func_80026798(void *, s32);
void bzero(s32, s32);


void func_800266D0b(void *, s32);

