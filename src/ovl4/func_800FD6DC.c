#include "common.h"

extern int func_8012DFF4();
extern f64 D_8014FC20;
extern f64 D_8014FC28;
extern f64 D_8014FC30;
extern struct { char pad[0x20]; int v; } *D_8015A6F0;

f32 func_800FD6DC(f32 arg0, f32 arg1) {
    f32 a;
    f32 t;
    f64 k;
    f32 r;

    k = D_8014FC20;
    a = arg0 * (f32) (D_8014FC28 - (f64) D_8015A6F0->v * k);
    do {
        t = arg0 * arg1;
        if (t < a) {
            a = t;
        }
    } while (0);
    r = (f32) (((f64) arg0 + ((f64) a * k * (f64) func_8012DFF4())) - ((f64) a * D_8014FC30));
    if ((f64) r < 0.0) {
        r = 0.0f;
    }
    return r;
}
