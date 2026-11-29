#include "common.h"

typedef struct { u8 p0[0x60]; s32 f60; u8 p64[0x24]; u16 f88; u8 p8A[0x72]; f32 fFC; u8 p100[4]; f32 f104; u8 p108[4]; s32 f10C; u8 p110[0x10]; f32 f120; u8 p124[4]; f32 f128; } T;
extern s32 func_8012EC28(void *);
extern s32 D_8014D1E8[];
void func_8013F8E4(T *t) {
    t->f88 &= 0xFFFE;
    t->f60 = func_8012EC28(&t->f120);
    t->f10C = D_8014D1E8[t->f60];
    t->fFC = t->f120;
    t->f104 = t->f128;
    switch (t->f60) {
    case 0: t->f104 = 265.0f; break;
    case 1: t->fFC = 265.0f; break;
    case 2: t->f104 = -265.0f; break;
    case 3: t->fFC = -265.0f; break;
    }
}
