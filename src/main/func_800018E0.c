#include "common.h"

struct E { s32 a, b, c, pad0[0x24/4-3], d, e; s16 f, g; s32 h, i; s32 pad[(0xB8-0x38)/4]; };
extern struct E *D_80060B90;
extern s16 D_800619B0;
void work_block_alloc(void) {
    s16 i = D_800619B0;
    struct E *p = &D_80060B90[i];
    p->a = 0;
    p->b = 0;
    p->c = 0;
    p->d = 0;
    p->e = 0;
    p->f = 0;
    p->g = 0;
    p->h = 0;
    p->i = 0;
    D_800619B0 = i + 1;
}

void func_800018E0(u8 *arg0, u8 *arg1, s32 arg2) {
    u8 t = (arg2 & 0xFF) * 2;
    if (arg2 & 0x80) {
        *arg1 = 0xFF;
        *arg0 = t;
        return;
    }
    *arg1 = 0;
    *arg0 = ~t;
}
