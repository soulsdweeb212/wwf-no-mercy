#include "common.h"

f32 func_8000567C(f32);
extern f64 D_8014E260;

void func_800E27C0(f32 *arg0, f32 *arg1) {
    f32 step;
    f32 val;
    f64 scale;

    scale = D_8014E260;
    step = (f32) ((f64) (*arg1 - *arg0) * scale);
    if (scale <= (f64) func_8000567C(step)) {
        val = *arg1 - step;
    } else {
        val = *arg0;
    }
    *arg1 = val;
}
