#include "common.h"

typedef struct { s32 a; s32 b; s32 c; u8 pad[0x4A]; s16 d; u8 pad2[0x28]; u8 flags; } T6F0;
typedef struct { u8 pad[0x14]; s32 v; } T618;
extern T6F0 *D_8015A6F0;
extern T618 *D_80159618;

void func_800FCEB4(s32 arg0) {
    T6F0 *p = D_8015A6F0;
    T618 *q = D_80159618;
    s32 t;
    p->a = arg0;
    p->b = 0;
    p->c = 0;
    t = q->v;
    p->flags &= 0xFC;
    p->d = t;
    D_8015A6F0->flags |= 1;
}

void func_800FCEFC(s32 arg0) {
    T6F0 *p = D_8015A6F0;
    T618 *q = D_80159618;
    s32 t;
    p->a = arg0;
    p->b = 0;
    p->c = 0;
    t = q->v;
    p->flags &= 0xFC;
    p->d = t;
    D_8015A6F0->flags |= 2;
}
