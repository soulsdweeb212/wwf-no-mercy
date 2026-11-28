#include "common.h"

extern f64 D_80055E98, D_80055EA0, D_80055EA8, D_80055EB0, D_80055EC0, D_80055EC8;
extern f64 D_80055ED0, D_80055ED8, D_80055EE0, D_80055EE8, D_80055EF0, D_80055EF8, D_80055F00;

f32 func_800290B0(f32 x) {
    f32 a, b;

    if (x == 0.0f) {
        return 1.0f;
    }
    if (x > 0.0f) {
        a = x * x;
        return (f64)x * D_80055ED0 + D_80055EF0 + (f64)a * D_80055ED8 + (f64)(a * x) * D_80055EE0 + (f64)(a * a) * D_80055EE8 + (f64)(a * a * x) * D_80055EF8 + (f64)(a * a * a) * D_80055F00;
    } else {
        x = -x;
        a = x * x;
        b = a * a;
        return 1.0 / ((f64)x * D_80055E98 + 1.0 + (f64)a * D_80055EA0 + (f64)(a * x) * D_80055EA8 + (f64)b * D_80055EB0 + (f64)(b * x) * D_80055EC0 + (f64)(b * a) * D_80055EC8);
    }
}
