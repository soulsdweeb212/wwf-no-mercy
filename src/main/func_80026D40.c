#include "common.h"

extern double D_80055E70;
typedef struct { u8 n, v0, v1, v2, v3, v4, v5; } E;
typedef struct { char pad[0x18]; E *tbl; } T1;
typedef struct { char pad0[0x58]; float f58, f5c, f60; int i64; char pad1[0x0C]; T1 *p74; char pad2[0x47]; u8 bf, c0, c1, c2, pad3[3]; u8 c6, c7, c8; } S;
u8 *func_80026D40(S *s, u8 *p) {
    int a;
    int n;
    E *e;
    u32 q;
    double k;
    a = *p++;
    if (a & 0x80) {
        a &= 0x7F;
        a <<= 8;
        a |= *p++;
    }
    q = a * 7 + (u32)s->p74->tbl;
    n = ((E *)q)->n;
    if (n == 0) {
        e = (E *)q;
        n = 1;
    } else {
        e = (E *)q;
    }
    s->bf = n;
    s->i64 = 0x400 / n;
    s->c0 = e->v0;
    k = D_80055E70;
    a = e->v1;
    s->c6 = a;
    s->f58 = (k / (float)a) * (float)((s->c1 = e->v2) - s->c0);
    a = e->v3;
    s->c7 = a;
    s->f5c = (k / (float)a) * (float)((s->c2 = e->v4) - s->c1);
    a = e->v5;
    s->c8 = a;
    s->f60 = k / (float)a;
    return p;
}
