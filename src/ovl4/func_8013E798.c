#include "common.h"

typedef struct Inner {
    char pad0[0x14];
    s32 f14;
    char pad18[0x6a];
    u16 f82;
    char pad84[6];
    u16 f8a;
    char pad8c[0x63];
    u8 fEF;
} Inner;
typedef struct Arg {
    char pad0[0x20];
    u16 f20;
    char pad22[0xa];
    Inner *p2c;
    s32 f30;
} Arg;
void func_800EB6D4(Inner *, int);
s32 func_8013E870(Inner *, s32, u16);

s32 func_8013E798(Arg *a) {
    Inner *p;
    int v;
    a->p2c->f8a &= 0xFF7F;
    p = a->p2c;
    if (p->f82 & 0x400) {
        if (!(a->f20 & 0x8000)) goto chk;
        v = 0xCF;
        goto call;
    }
    if ((a->f20 & 0x8000) && (v = 0x8B, (p->fEF & 1))) goto call;
chk:
    if (func_8013E870(a->p2c, a->f30, a->f20)) return 1;
    if (a->f20 & 0x8000) {
        p = a->p2c;
        v = 0x50;
        if (p->f14 == 0x1B) {
            p->f8a |= 0x80;
            p = a->p2c;
        }
call:
        func_800EB6D4(p, v);
        return 1;
    }
    return 0;
}
