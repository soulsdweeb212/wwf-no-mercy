#include "common.h"

extern f64 D_80055BA0, D_80055BA8, D_80055BB0, D_80055BB8;

f32 func_80011270(f32 x) {
    f64 lo;
    if (x >= 0.0) {
        while (x > D_80055BA0) {
            x = x - D_80055BA8;
        }
    } else {
        lo = D_80055BB0;
        if (x <= lo) {
            do {
                x = x + D_80055BB8;
            } while (x <= lo);
        }
    }
    return x;
}
