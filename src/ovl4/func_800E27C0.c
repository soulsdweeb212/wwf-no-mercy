#include "common.h"

f32 func_8000567C(f32);
extern f64 D_8014E260;

void func_800E27C0(f32 *arg0, f32 *arg1) {
    f32 temp_fs1;
    f32 var_fv0;
    f64 temp_fs0;

    temp_fs0 = D_8014E260;
    temp_fs1 = (f32) ((f64) (*arg1 - *arg0) * temp_fs0);
    if (temp_fs0 <= (f64) func_8000567C(temp_fs1)) {
        var_fv0 = *arg1 - temp_fs1;
    } else {
        var_fv0 = *arg0;
    }
    *arg1 = var_fv0;
}
