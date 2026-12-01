#include "common.h"

typedef struct {
    s32 min;
    s32 max;
} Range;

typedef struct {
    u8 pad0[0x54];
    s16 unk54;
} Obj;

void func_800DABC0_ovl1(s32, Range *, Range *);
void func_8011C5D4_ovl3(s32 *, s32, s32, Range *, Range *, s32, s32);

void func_8011C8C0_ovl3(s32 *arg0, Obj *arg1, s32 arg2, s32 arg3) {
    Range x;
    Range y;
    s32 g;

    g = *arg0;
    func_800DABC0_ovl1(arg1->unk54, &x, &y);
    func_8011C5D4_ovl3(&g, arg2, arg3, &x, &y, 2, 0);
    *arg0 = g;
}
