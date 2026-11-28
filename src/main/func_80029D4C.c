#include "common.h"

typedef struct { char pad0[0x58]; float f58, f5c, f60; int i64; char pad1[0x57]; u8 bf, c0, c1, c2, pad2[3]; u8 c6, c7, c8; } S;
u8 *func_80029D4C(S *s, u8 *p) {
    u8 a, b;
    a = *p++;
    if (a == 0) a = 1;
    s->bf = a;
    s->i64 = 0x400 / a;
    s->c0 = *p++;
    a = *p;
    s->c6 = a;
    p++;
    b = *p;
    s->c1 = b;
    s->f58 = (1.0 / (float)a) * (float)(b - s->c0);
    p++;
    a = *p;
    s->c7 = a;
    p++;
    b = *p;
    s->c2 = b;
    s->f5c = (1.0 / (float)a) * (float)(b - s->c1);
    p++;
    a = *p;
    s->c8 = a;
    s->f60 = 1.0 / (float)a;
    return p + 1;
}
