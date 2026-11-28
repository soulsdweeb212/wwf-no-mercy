#include "common.h"

typedef struct { u8 p0[2]; s8 a; s8 b; u8 p1[2]; u8 c; u8 p2[0xD]; s32 d; u8 pad[0x1C]; } E34;
typedef struct { u8 p0[0xC]; s32 c; s32 s10; s32 *q; u8 p1[2]; u8 e; } O;
typedef struct { s32 f0; u8 p[0x28]; s16 g; s16 h; s32 j; s32 i; } Q;
typedef struct { u8 p0[0xC]; s32 c; s32 s10; Q *q; u8 p1[2]; u8 e; } O2;
int func_80001684(void *, s8);
void func_8000CAA8(void *);
void func_80010034(void *);
void func_8000093C(void *);

void func_8001062C(O *o, E34 *e, s32 a2, s16 i) {
    E34 *t = (E34 *)(i * 0x34 + (s32)e);
    s32 d = t->d;
    o->s10 = a2;
    o->c = d;
    func_80001684(o, t->a);
    *o->q = 0;
}

void func_80010688(O2 *o, E34 *e, s32 a2, s16 i) {
    E34 *t = (E34 *)(i * 0x34 + (s32)e);
    Q *q;
    o->e = t->c;
    o->c = t->d;
    func_80001684(o, t->a);
    q = o->q;
    q->f0 = 1;
    q->g = (s8)(u8)t->a;
    q->h = (s8)t->b;
    q->j = t->d;
    q->i = a2;
}

void func_800105B4(E34 *p, void *a1, s16 n) {
    u32 i = 0;
    s32 pad[2];
    if (n != 0) {
        do {
            func_8000CAA8(p);
            func_80010034(p);
            i++;
            p++;
        } while (i < n);
    }
    func_8000093C(a1);
}

void func_8001076C(u16 *p, s32 m0) {
    u32 i;
    s32 m = m0 & 0xFF;
    for (i = 0; i < 16; i++) {
        u32 v;
        u32 a, b;
        switch (m) {
        case 0: v = *p >> 8; break;
        case 1: v = *p >> 3; break;
        default: v = *p << 2; break;
        }
        b = v & 0xF8;
        a = b;
        if (b & 0xFFFF) {
            b = (b + 7) & 0xFFFF;
            a = (b >> 1) + 0x80;
            b = (b >> 2) + 0xC0;
        }
        *p = b | (a << 8);
        p++;
    }
}
