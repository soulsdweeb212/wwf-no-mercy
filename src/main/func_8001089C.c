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
void func_8000093C(s32);
void func_80001684(s32);
void func_8000161C(void *);

s32 func_80010980(S88 *p, s32 cnt) {
    s32 r;
    u16 idx;
    u16 ni;
    if (p != NULL) {
        idx = p->i;
        r = p->a + idx * 16;
        ni = idx + cnt;
        p->i = ni;
        if (p->n < ni) {
            r = 0;
        }
    } else {
        r = func_800007D4((cnt & 0xFFFF) * 16);
    }
    return r;
}

void func_8001089C(S88 *p, u16 a, u16 b) {
    if (p->a != 0) {
        func_8000093C(p->a);
        p->a = 0;
    }
    p->i = 0;
    p->n = a;
    p->a = func_800007D4(a * 16);
    if (p->b != 0) {
        func_8000093C(p->b);
        p->b = 0;
    }
    p->j = 0;
    p->m = b;
    p->b = func_800007D4(b * 8);
}

void func_80010800(u16 *p, u8 mode) {
    u32 i;
    for (i = 0; i < 16; i++) {
        u32 v;
        u32 hi;
        u32 lo;
        if (mode == 1) {
            v = *p >> 3;
        } else if (mode == 0) {
            v = *p >> 8;
        } else {
            v = *p << 2;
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
typedef struct A0 {
    u8 pad[0xC];
    s32 c;
    struct B0 *d;
} A0;
typedef struct B0 {
    u8 pad[0x2C];
    s16 x;
    s16 y;
    s32 z;
    s32 w;
} B0;
typedef struct A1 {
    u8 pad[0x18];
    s32 q;
} A1;

void func_8000E014(A0 *a, A1 *b, A2 *c) {
    a->c = c->z;
    func_80001684(c->x);
    a->d->z = c->z;
    a->d->x = c->x;
    a->d->y = c->y;
    a->d->w = b->q;
    func_8000161C(a);
}
