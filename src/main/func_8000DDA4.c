#include "common.h"

s32 func_80008350(s32 n, u8 *buf, s32 *pos) {
    s32 p = *pos;
    u8 *b = buf + p / 8;
    *pos = p + n;
    return ((b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24)) >> (p & 7)) & ((1 << n) - 1);
}

void func_800266D0(void *, s32, s32);
void func_800266E4(void *, s32, s32);
s32 func_80026798(void *, s32);
void bzero(s32, s32);

void func_800083BC(s32 a, u8 *buf, s32 n) {
    u8 st[16];
    s32 sz = (n * 7 + 7) / 8;
    u8 *p;
    u8 *end;
    func_800266D0(st, a, sz & 0xFF);
    bzero(a, sz);
    p = buf;
    if (n > 0) {
        end = p + n;
        do {
            func_800266E4(st, *p++, 7);
        } while (p < end);
    }
}

void func_80008468(s8 *buf, s32 unused, s32 n) {
    u8 st[16];
    s32 sz = (n * 7 + 7) / 8;
    s8 *p = buf;
    s8 *end;
    func_800266D0(st, 0, sz & 0xFF);
    if (n > 0) {
        end = p + n;
        do {
            *p++ = func_80026798(st, 7);
        } while (p < end);
    }
}

typedef struct SD {
    s16 a;
    s16 b;
    u8 *c;
    u8 *d[3];
    u8 *e;
    u8 *f[3];
} SD;

u8 *func_80010980(s32, s32);
u8 *func_800109E8(s32, s32);

void func_8000DDA4(SD *s) {
    u32 i;
    s->a = 1;
    s->b = 0;
    s->c = func_80010980(0, 0xC0);
    for (i = 0; i < 3; i++) {
        s->d[i] = s->c + (i << 10);
    }
    s->e = func_800109E8(0, 0xC);
    for (i = 0; i < 3; i++) {
        s->f[i] = s->e + (i << 5);
    }
}
