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

extern f64 D_801503F0;
extern void *D_8015A6F0;

f32 func_80107584(void *arg0) {
    f32 var_ft0;
    s16 temp_v1;

    temp_v1 = M2C_FIELD(arg0, s16 *, 0x3C);
    if (temp_v1 >= 0x81) {
        var_ft0 = 0.55f;
    } else {
        var_ft0 = 0.75f;
        if (temp_v1 >= 0x41) {
            var_ft0 = 0.65f;
        }
    }
    return (f32) ((f64) var_ft0 + ((f64) (((M2C_FIELD(D_8015A6F0, s16 *, 0x3E) * 0x10) / 100) - 8) * D_801503F0));
}
