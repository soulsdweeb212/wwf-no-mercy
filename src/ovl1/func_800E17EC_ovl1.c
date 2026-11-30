#include "common.h"

typedef struct {
    s16 v;
    s16 t;
} Key;

f32 func_800DEF28_ovl1(s32, Key *, s32, u8 *);
extern u8 D_80104560[];

s32 func_800E17EC_ovl1(Key *arg0, s32 arg1, s32 arg2, f32 *arg3, s32 arg4) {
    s32 i;

    for (i = 0; i < arg1; i++) {
        if (arg0[i].t >= arg2) {
            break;
        }
    }
    if (i == arg1) {
        *arg3 = arg0[arg1 - 1].v;
        return 0;
    }
    if (arg1 == 2) {
        *arg3 = arg0[0].v + (f64) ((arg0[1].v - arg0[0].v) * arg2) / arg0[1].t;
    } else {
        *arg3 = func_800DEF28_ovl1(arg2, arg0, arg1, D_80104560 + (arg4 << 8));
    }
    return -1;
}
