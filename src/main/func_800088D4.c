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

s32 func_80007F34(u8 *);                            /* extern */
s32 func_80008594(u8 *, M2C_UNK);                   /* extern */
s32 func_80008720();                                /* extern */
s32 func_80008824(s32);                             /* extern */
u8 *func_8000A888(s32, s32);                        /* extern */

s32 func_800088D4(s32 arg0, M2C_UNK arg1) {
    s32 temp_s0;
    s32 temp_s0_2;
    s32 var_s2;
    u8 *var_s1;

    temp_s0 = func_80008720();
    var_s1 = func_8000A888(temp_s0, func_80008824(arg0));
    var_s2 = 0;
    if (*var_s1 != 0) {
        do {
            temp_s0_2 = func_80008594(var_s1, arg1);
            var_s1 = &var_s1[func_80007F34(var_s1)];
            var_s2 += temp_s0_2;
        } while (*var_s1 != 0);
    }
    return var_s2;
}
