#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

f32 func_8000567C(f32);                             /* extern */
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
