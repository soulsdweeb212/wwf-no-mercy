#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
    u16 unkA;
} Tex;
void func_800DF994_ovl1(s32 *, s32, u16, u16, u16 *, u16 *);
Tex *func_800E0760_ovl1(s32, s32);

Tex *func_800E0804_ovl1(s32 *arg0, s32 arg1, s32 arg2) {
    s32 g;
    Tex *t;
    u16 *pal;
    s32 n;

    g = *arg0;
    t = func_800E0760_ovl1(arg1, arg2);
    if (t != NULL) {
        n = t->unkA;
        pal = (u16 *)((u8 *)t + 0x10);
        func_800DF994_ovl1(&g, t->unk8 == 8, t->unk4, t->unk6, pal + n, pal);
        *arg0 = g;
        return t;
    }
    return NULL;
}
