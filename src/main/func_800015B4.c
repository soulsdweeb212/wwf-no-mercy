#include "common.h"

extern s32 D_800435F4[];
extern s32 D_80057184;
void func_8000071C(s32 arg0) {
    D_80057184 = D_800435F4[arg0 & 1];
}

struct A { s32 a, b, c, d, e, f; s8 g, h, i; };
void func_80038820(void *);
void func_80038AC0(void *, s32, s32, s32);
void func_800015B4(struct A *arg0, s8 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->g = arg1;
    arg0->h = 0;
    arg0->i = 0;
    arg0->a = 0;
    arg0->b = 0;
    arg0->c = 0;
    arg0->d = 0;
    arg0->e = 0;
    arg0->f = 0;
    func_80038AC0((s8 *)arg0 + 0x1C, arg2, arg3, arg4);
    func_80038820((s8 *)arg0 + 0x5C);
    func_80038820((s8 *)arg0 + 0x9C);
}

struct B { s32 a, b, c; s32 pad[0x1B-3+0]; };
struct E { s32 a, b, c, pad0[0x24/4-3], d, e; s16 f, g; s32 h, i; s32 pad[(0xB8-0x38)/4]; };
extern struct E *D_80060B90;
extern s16 D_800619B0;
void work_block_alloc(void) {
    struct E *p = D_80060B90 + D_800619B0;
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    p->e = 0;
    p->f = 0;
    p->g = 0;
    p->h = 0;
    p->i = 0;
    D_800619B0++;
}

void func_800018E0(s8 *arg0, s8 *arg1, s32 arg2) {
    s8 t = (arg2 & 0xFF) * 2;
    if (arg2 & 0x80) {
        *arg1 = 0xFF;
        *arg0 = t;
        return;
    }
    *arg1 = 0;
    *arg0 = ~t;
}
