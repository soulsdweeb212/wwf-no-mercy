#include "common.h"

extern f64 D_80055818;
extern f32 D_80062BA8;
extern f32 D_80062BB0;
extern f32 D_80062BB8;
extern f32 D_80062BC0;
extern f32 D_80062BC8;
extern f32 D_80062BD0;
extern f32 D_80062BD8;
extern f32 D_80062BE0;

s32 func_8000214C(f32 *a, f32 *b) {
    f32 n0 = D_80062BA8 * a[0];
    f32 n1 = D_80062BA8 * b[0];
    f32 d0 = D_80062BB0 * a[0];
    f32 d1 = D_80062BB0 * b[0];
    n0 += D_80062BB8 * a[1];
    n1 += D_80062BB8 * b[1];
    d0 += D_80062BC0 * a[1];
    d1 += D_80062BC0 * b[1];
    n0 += D_80062BC8 * a[2];
    d0 += D_80062BD0 * a[2];
    d1 += D_80062BD0 * b[2];
    n1 += D_80062BC8 * b[2];
    d0 += D_80062BE0;
    n0 += D_80062BD8;
    n1 += D_80062BD8;
    d1 += D_80062BE0;
    d0 = (f32)((f64)d0 + D_80055818);
    d1 = (f32)((f64)d1 + D_80055818);
    n0 = n0 / d0;
    n1 = n1 / d1;
    return n0 < n1;
}
