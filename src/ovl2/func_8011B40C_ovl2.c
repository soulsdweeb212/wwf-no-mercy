#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    s16 pad[6];
} Vtx;

f32 func_80034EF0(f32);
f32 func_80036460(f32);

void func_8011B40C_ovl2(Vtx *arg0, s32 arg1) {
    f32 a;
    f32 b;
    f32 c;
    f32 d;

    a = arg1 * (3.14159 * (1.0 / 180));
    arg0[0].x = (f32)(func_80036460(a) * 144.0);
    b = (arg1 + 90) * (3.14159 * (1.0 / 180));
    arg0[1].x = (f32)(func_80036460(b) * 144.0);
    c = (arg1 + 180) * (3.14159 * (1.0 / 180));
    arg0[3].x = (f32)(func_80036460(c) * 144.0);
    d = (arg1 + 270) * (3.14159 * (1.0 / 180));
    arg0[2].x = (f32)(func_80036460(d) * 144.0);
    arg0[0].y = (f32)(func_80034EF0(a) * 144.0);
    arg0[1].y = (f32)(func_80034EF0(b) * 144.0);
    arg0[3].y = (f32)(func_80034EF0(c) * 144.0);
    arg0[2].y = (f32)(func_80034EF0(d) * 144.0);
}
