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

M2C_UNK func_8000CAA8(s32);                         /* extern */
M2C_UNK func_8000D3F8(s32, s32);                    /* extern */

void func_800154E0(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;
    u32 var_s2;

    var_s2 = 0;
    var_s1 = arg0;
    var_s0 = arg1;
    do {
        func_8000CAA8(var_s0);
        func_8000D3F8(var_s1, var_s0);
        var_s1 += 0xDC;
        var_s2 += 1;
        var_s0 += 0x34;
    } while (var_s2 < 0x14U);
}
