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

void func_800083BC(s32 a, u8 *buf, s32 n) {
    s32 st;
    s32 sz = (n * 7 + 7) / 8;
    u8 *p;
    s32 end;
    func_800266D0(&st, a, sz & 0xFF);
    bzero(a, sz);
    p = buf;
    if (n > 0) {
        end = n + (s32)p;
        do {
            u8 c = *p;
            p++;
            func_800266E4(&st, c, 7);
        } while ((s32)p < end);
    }
}

void func_800266D0b(void *, s32);

void func_80008468(s8 *buf, s32 unused, s32 n) {
    s32 st;
    s32 sz = (n * 7 + 7) / 8;
    s8 *p = buf;
    s32 end;
    func_800266D0b(&st, sz & 0xFF);
    if (n > 0) {
        end = n + (s32)p;
        do {
            *p = func_80026798(&st, 7);
            p++;
        } while ((s32)p < end);
    }
}
