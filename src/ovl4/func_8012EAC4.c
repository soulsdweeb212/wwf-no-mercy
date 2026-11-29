#include "common.h"

void func_8012ECA0(f32 *);
void func_8012ED0C(f32, f32);
f32 func_8012E158(s32);
f32 func_80036460(f32);
f32 func_80034EF0(f32);
s32 func_8012ED34(f32, f32);

void func_8012EA74(void);

void func_8012EAC4(s32 arg0, f32 arg1, f32 *arg2) {
    arg2[0] = arg1 * func_80036460(func_8012E158(arg0));
    arg2[2] = arg1 * func_80034EF0(func_8012E158(arg0));
    arg2[1] = 0;
}

