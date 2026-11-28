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

extern void *D_80091C84;

s32 func_8000A638(s32 arg0) {
    s32 temp_v0;
    s32 temp_v1;
    s32 var_a2;
    s32 var_a3;
    s32 var_t0;
    s32 var_v0;
    void *var_a1;

    var_t0 = 0;
    var_a3 = 0;
    var_a2 = 0;
    var_a1 = D_80091C84;
    do {
        var_a2 += 1;
        temp_v0 = M2C_FIELD(var_a1, s32 *, 4);
        temp_v1 = M2C_FIELD(var_a1, s32 *, 0);
        var_a1 += 0x1C;
        var_a3 += temp_v0 == 0;
        var_t0 += temp_v1 == 0;
    } while (var_a2 < 0x80);
    var_v0 = var_a3;
    if (arg0 == 0) {
        var_v0 = var_t0;
    }
    return var_v0;
}
