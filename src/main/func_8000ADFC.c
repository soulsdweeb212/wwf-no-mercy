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

u32 func_8000A6DC();                                /* extern */
u32 func_8000A758(s32);                             /* extern */

s32 func_8000ADFC(s32 arg0) {
    u32 var_v0;

    if (arg0 & 0x1000) {
        var_v0 = func_8000A758(arg0 & 0xFFF) >> 8;
    } else {
        var_v0 = func_8000A6DC() >> 8;
    }
    return var_v0 & 0xFF;
}
