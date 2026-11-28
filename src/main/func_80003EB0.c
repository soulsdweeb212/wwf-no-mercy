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

s16 func_80003E90(s16);                             /* extern */

s16 func_80003EB0(s16 arg0, s16 arg1) {
    s16 temp_s0;
    s16 var_a0;

    temp_s0 = func_80003E90(arg0);
    var_a0 = func_80003E90(arg1);
    if (var_a0 < temp_s0) {
        var_a0 += 8;
    }
    return (s16) (var_a0 - temp_s0);
}
