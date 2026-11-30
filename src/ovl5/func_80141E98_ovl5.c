#include "common.h"

f32 func_80036460(f32);
f32 func_80034EF0(f32);
void bzero(void *, s32);

/* 2D matrix: position (arg1, arg2), angle arg3, scale (arg4, arg5). */
void func_80141E98_ovl5(f32 (*arg0)[4], f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 s;
    f32 c;

    bzero(arg0, 0x40);
    s = func_80036460(arg3);
    c = func_80034EF0(arg3);
    arg0[0][0] = c * arg4;
    arg0[0][1] = s * arg5;
    arg0[1][0] = -s * arg4;
    arg0[1][1] = c * arg5;
    arg0[2][2] = 1.0f;
    arg0[3][0] = arg1;
    arg0[3][1] = arg2;
    arg0[3][3] = 1.0f;
}
