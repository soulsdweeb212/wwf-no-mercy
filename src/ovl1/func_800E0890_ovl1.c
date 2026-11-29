#include "common.h"

typedef struct {
    s32 unk0;
    u16 unk4;
    u16 unk6;
    u8 unk8;
} Tex;
void func_800DFD84_ovl1(s32 *, s32, u16, u16, s32, s32, s32, s32, s32, s32);
Tex *func_800E0680_ovl1(s32, s32 *, s32 *);

Tex *func_800E0890_ovl1(s32 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 x;
    s32 y;
    s32 g;
    Tex *t;

    g = *arg0;
    t = func_800E0680_ovl1(arg1, &x, &y);
    if (t == NULL) {
        return NULL;
    }
    func_800DFD84_ovl1(&g, t->unk8 == 8, t->unk4, t->unk6, x, y, arg2, arg3, arg4, arg5);
    *arg0 = g;
    return t;
}
