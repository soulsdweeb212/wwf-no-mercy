#include "common.h"

typedef struct { u8 pad[4]; u8 b4, b5, b6, b7, b8, idx; u8 pad2[2]; u32 c; } PiDev;
extern PiDev *__osCurrentHandle[];

s32 func_8003D250(PiDev *a, u32 arg1, u32 *arg2) {
    PiDev *d, *tmp;
    u8 t;

    while (*(vu32 *)0xA4600010 & 3) {
    }
    t = a->idx;
    tmp = __osCurrentHandle[t];
    if (tmp->b4 != a->b4) {
        d = tmp;
        if (t == 0) {
            if (d->b5 != a->b5) *(vu32 *)0xA4600014 = a->b5;
            if (d->b6 != a->b6) *(vu32 *)0xA460001C = a->b6;
            if (d->b7 != a->b7) *(vu32 *)0xA4600020 = a->b7;
            if (d->b8 != a->b8) *(vu32 *)0xA4600018 = a->b8;
        } else {
            if (d->b5 != a->b5) *(vu32 *)0xA4600024 = a->b5;
            if (d->b6 != a->b6) *(vu32 *)0xA460002C = a->b6;
            if (d->b7 != a->b7) *(vu32 *)0xA4600030 = a->b7;
            if (d->b8 != a->b8) *(vu32 *)0xA4600028 = a->b8;
        }
        d->b4 = a->b4;
        d->b5 = a->b5;
        d->b6 = a->b6;
        d->b7 = a->b7;
        d->b8 = a->b8;
    }
    *arg2 = *(u32 *)(a->c | arg1 | 0xA0000000);
    return 0;
}
