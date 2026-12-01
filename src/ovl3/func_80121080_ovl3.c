#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x61];
    u8 unk61;
} Obj;

void func_80120D98_ovl3(s32 *, Obj *, s32, s32, s32);

void func_80121080_ovl3(s32 *arg0, Obj *arg1) {
    Range x; /* unused */
    Range y;
    s32 g;

    g = *arg0;
    func_80120D98_ovl3(&g, arg1, arg1->unk61, 0, 0);
    *arg0 = g;
}
