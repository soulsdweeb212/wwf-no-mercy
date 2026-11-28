#include "common.h"

typedef struct S88 {
    s32 a;
    u16 n;
    u16 i;
    s32 b;
    u16 m;
    u16 j;
} S88;

s32 func_800007D4(s32);
void func_80001684(void *, s32);
void func_8000161C(void *);

s32 func_80010980(S88 *p, s32 cnt) {
    s32 r;
    u16 idx;
    if (p != NULL) {
        idx = p->i;
        r = p->a + idx * 16;
        idx += cnt;
        p->i = idx;
        r = (p->n >= idx) ? r : 0;
    } else {
        r = func_800007D4((cnt & 0xFFFF) * 16);
    }
    return r;
}

void func_80010800(u16 *p, u8 mode) {
    u32 i;
    for (i = 0; i < 16; i++) {
        u32 v;
        u32 hi;
        u32 lo;
        switch (mode) {
        case 1:
            v = *p >> 3;
            break;
        case 0:
            v = *p >> 8;
            break;
        default:
            v = *p << 2;
            break;
        }
        lo = v & 0xF8;
        hi = lo;
        if ((u16)lo) {
            hi = lo + 7;
            lo = 0xFF - (((0xFF - lo) * (0xFF - lo) & 0xFFFF) >> 8);
        }
        *p = lo | (hi << 8);
        p += 1;
    }
}

typedef struct A2 {
    u8 pad[2];
    s8 x;
    s8 y;
    s32 z;
} A2;
typedef struct B0 {
    u8 pad[0x2C];
    s16 x;
    s16 y;
    s32 z;
    s32 w;
} B0;
typedef struct A0 {
    u8 pad[0xC];
    s32 c;
    s32 pad2;
    B0 *d;
} A0;
typedef struct A1 {
    u8 pad[0x18];
    s32 q;
} A1;

void func_8000E014(A0 *a, A1 *b, A2 *c) {
    B0 *d;
    a->c = c->z;
    func_80001684(a, c->x);
    d = a->d;
    d->z = c->z;
    d->x = c->x;
    d->y = c->y;
    d->w = b->q;
    func_8000161C(a);
}
