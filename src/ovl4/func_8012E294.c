#include "common.h"

s32 func_8012E0DC(s32);
f32 func_8012E158(s32);
f32 func_80034EF0(f32);
f32 func_80036460(f32);

s32 func_8012E294(s32 a, s32 b) {
    s32 d = a - b;
    if (func_8012E0DC(d) >= 0x801) {
        if (d < 0) {
            d += 0x1000;
        } else {
            d -= 0x1000;
        }
    }
    return d;
}

typedef struct { f32 x, y, z; } V3;

