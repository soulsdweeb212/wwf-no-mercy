#include "common.h"

typedef struct { f32 x, y, z; } V3;
s32 func_8012CB8C(void *, s32, s32, f32, s32, s32, s32, s32, s32, s32);
void func_80131BD0(void *, V3 *);

s32 func_8012C884(void *arg0, s32 arg1, V3 *arg2);

s32 func_8012C928(void *arg0, f32 arg1, u16 arg2, s32 arg3);

s32 func_8012C974(void *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4) {
    return func_8012CB8C(arg0, arg1, arg2, arg3, 0, 0, 0, 0, arg4, 1) & 0xFFFF;
}
