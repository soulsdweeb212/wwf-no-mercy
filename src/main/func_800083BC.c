#include "common.h"

void func_800266D0(void *, s32, u8);
void func_800266E4(void *, s32, s32);
void bzero(s32, s32);

void func_800083BC(s32 a, u8 *buf, s32 n) {
    s32 st[2];
    s32 p;
    s32 sz;
    s32 x;
    p = n * 7 + 7;
    sz = p / 8;
    func_800266D0(st, a, sz);
    bzero(a, sz);
    if (n > 0) {
        x = ((u8)p >> 8) + ((sz & 0x1FF) >> 9) + ((n & 0x1FF) >> 9);
        p = (s32)buf;
        n = n + p + x;
        do {
            func_800266E4(st, *(u8 *)p, 7);
            p++;
        } while (p < n);
    }
}
