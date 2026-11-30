#include "common.h"

f32 func_80034EF0(f32);
f32 func_80036460(f32);

void func_801127B0_ovl2(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s32 *arg4, s32 arg5, s32 arg6) {
    f32 ang = arg2 * (3.14159 / 1800);
    f32 s = func_80036460(ang);
    f32 c = func_80034EF0(ang);
    arg3[0] = arg0 + (-arg5 * c + -arg6 * s) * 1.5f;
    arg3[1] = arg0 + (arg5 * c + -arg6 * s) * 1.5f;
    arg3[2] = arg0 + (-arg5 * c + arg6 * s) * 1.5f;
    arg3[3] = arg0 + (arg5 * c + arg6 * s) * 1.5f;
    arg4[0] = arg1 + (-arg6 * c - -arg5 * s);
    arg4[1] = arg1 + (-arg6 * c - arg5 * s);
    arg4[2] = arg1 + (arg6 * c - -arg5 * s);
    arg4[3] = arg1 + (arg6 * c - arg5 * s);
}
