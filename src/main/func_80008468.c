#include "common.h"

void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
s32 func_80026798(void *, s32);
void bzero(s32, s32);

void func_800083BC(s32 a, u8 *buf, s32 n) {
    s32 st;
    s32 sz = (n * 7 + 7) / 8;
    func_800266D0(&st, a, sz & 0xFF);
    bzero(a, sz);
    if (n > 0) {
        s32 end = n + (s32)buf;
        do {
            u8 c = *buf;
            buf++;
            func_800266E4(&st, c, 7);
        } while ((s32)buf < end);
    }
}

void func_80008468(s8 *buf, s32 x, s32 n) {
    s32 st;
    s32 sz = (n * 7 + 7) / 8;
    func_800266D0(&st, x, sz & 0xFF);
    if (n > 0) {
        s32 end = n + (s32)buf;
        do {
            *buf = func_80026798(&st, 7);
            buf++;
        } while ((s32)buf < end);
    }
}
