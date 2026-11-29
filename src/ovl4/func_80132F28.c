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

s32 func_80132F28(s32 arg0) {
    s32 temp_a0;
    s32 var_v1;

    temp_a0 = arg0 & 0xF00;
    var_v1 = temp_a0 == 0x800;
    if (temp_a0 == 0x900) {
        var_v1 = 2;
    }
    if (temp_a0 == 0x100) {
        var_v1 = 3;
    }
    if (temp_a0 == 0x500) {
        var_v1 = 4;
    }
    if (temp_a0 == 0x400) {
        var_v1 = 5;
    }
    if (temp_a0 == 0x600) {
        var_v1 = 6;
    }
    if (temp_a0 == 0x200) {
        var_v1 = 7;
    }
    if (temp_a0 == 0xA00) {
        var_v1 = 8;
    }
    return var_v1;
}
