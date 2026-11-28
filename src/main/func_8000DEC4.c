#include "common.h"

typedef struct { u32 w0, w1; } G;
typedef struct { u16 u0; u16 idx; void *p4; int p8[3]; int p14; G *dl[3]; } A0;
typedef struct { char pad[0x2C]; s16 s2C, s2E; int i30, i34; } Q;
typedef struct { char pad[0xC]; int pC; int p10; Q *p14; } A1;
typedef struct { u8 b0; s8 b1; s8 b2; s8 b3; void *p4; u32 p8; } A2;
typedef struct { char pad[8]; u32 p8; } A3;
void bcopy(void *, int, int);
void func_80001684(A1 *, int);
void func_8000161C(A1 *);
void func_8000DEC4(A0 *a, A1 *b, A2 *c, A3 *d) {
    int t;
    G *g, *h, *i;
    Q *q;
    a->idx = ((s16)(a->idx + 1)) % 3;
    t = a->p8[(s16)a->idx];
    bcopy(c->p4, t, c->b2 << 4);
    g = a->dl[(s16)a->idx];
    h = g++;
    h->w0 = 0xDE000000;
    h->w1 = d->p8 - 0x80000000;
    i = g++;
    i->w0 = 0xDE000000;
    i->w1 = c->p8 - 0x80000000;
    g->w0 = 0xDF000000;
    g->w1 = 0;
    b->pC = t;
    func_80001684(b, c->b2);
    q = b->p14;
    q->i30 = t;
    q->s2C = c->b2;
    q->s2E = c->b3;
    q->i34 = (int)a->dl[(s16)a->idx];
    func_8000161C(b);
}
