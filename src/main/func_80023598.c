#include "common.h"

extern s32 D_80084620[];
extern u8 D_80084000[];
extern u8 D_8005288C[];
extern u8 D_800528BC[];
s16 func_8000214C(void *, void *);
void func_80022098(void *);
void func_80001684(void *, s16);

typedef struct { u8 p0[0xC]; s32 f0c; void *f10; s32 *f14; } T;

s32 func_80023234(s32 i) {
    return D_80084620[i & 3];
}

void func_800231A4(void) {
    int i;
    for (i = 0; i < 4; i++) {
        if (func_8000214C(D_800528BC + i * 12, D_8005288C + i * 12) == 0)
            D_80084620[i] = 0;
        else
            D_80084620[i] = 5;
    }
}

void func_800230E4(void) {
    int i;
    for (i = 0; i < 4; i++)
        func_80022098(D_80084000 + i * 0xDC);
}

void func_80023598(T *t, s32 a, s32 b, s16 c) {
    s32 *q;
    *((u8 *)t + 0x1A) = 0;
    t->f0c = a;
    func_80001684(t, c);
    q = t->f14;
    q[0] = 1;
    *(s16 *)((u8 *)q + 0x2C) = c;
    *(s16 *)((u8 *)q + 0x2E) = 0;
    q[0xC] = a;
    q[0xD] = b;
}
