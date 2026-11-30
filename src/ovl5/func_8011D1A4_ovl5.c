#include "common.h"

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
s32 func_801409D4_ovl5(s32, s32, s32, Arg *, s32, s32);

void func_8011D1A4_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Arg a;

    a.n = 10;
    a.x = arg0;
    a.y = arg1;
    func_801409D4_ovl5(0, 4, 0xB, &a, 0, 0);
    func_801409D4_ovl5(0, 5, 0xB, &a, 0, 0);
    a.y = arg1 + arg3;
    func_801409D4_ovl5(0, 6, 0xB, &a, 0, 0);
    a.x = arg0 + arg2;
    a.y = arg1;
    func_801409D4_ovl5(0, 7, 0xB, &a, 0, 0);
    a.x = arg2;
    a.y = arg3;
    func_801409D4_ovl5(0, 4, 0xE, &a, 0, 0);
    a.x = arg2;
    a.y = 1.0f;
    func_801409D4_ovl5(0, 5, 0xE, &a, 0, 0);
    func_801409D4_ovl5(0, 6, 0xE, &a, 0, 0);
    a.x = 1.0f;
    a.y = arg3;
    func_801409D4_ovl5(0, 7, 0xE, &a, 0, 0);
}
