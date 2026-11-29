#include "common.h"

f32 func_8012EF14(s32, void *);
f32 func_8012E0F0(f32);
extern char D_8014D19C;
extern f64 D_80151108;
extern f64 D_80151110;

s32 func_8012ED58(s32 a) {
    f64 t;
    s32 r;
    r = 0xF00;
    t = func_8012E0F0(func_8012EF14(a, &D_8014D19C));
    if (D_80151108 < t) {
        r = 0x300;
    }
    if (t < D_80151110) {
        r = 0xC00;
    }
    return r;
}
