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

s32 func_8012E0DC(s32);                             /* extern */
s32 func_8012E294(s32, s32);                        /* extern */
s32 func_8012EA9C(void *, void *);                  /* extern */

s32 func_801117E4(void *arg0, void *arg1, s32 arg2) {
    s32 var_s2;
    u16 temp_a0;

    temp_a0 = M2C_FIELD(arg0, u16 *, 0x86);
    if (!(temp_a0 & 0x20)) {
        if ((arg2 & 4) && (M2C_FIELD(arg0, u16 *, 0x82) & M2C_FIELD(arg1, u16 *, 0x82) & 0x3C5) && (M2C_FIELD(arg1, u16 *, 0x80) & 8)) {
            if (M2C_FIELD(arg0, s32 *, 0x10) != M2C_FIELD(arg1, s16 *, 0x9E)) {
                if (temp_a0 & 0x2000) {
                    var_s2 = M2C_FIELD(arg0, s32 *, 0x28);
                } else {
                    var_s2 = M2C_FIELD(arg0, s32 *, 0x10C);
                }
                if (func_8012E0DC(func_8012E294(func_8012EA9C(arg0 + 0x120, arg1 + 0x120), var_s2)) < 0x2AA) {
                    M2C_FIELD(arg0, s32 *, 0x10) = (s32) M2C_FIELD(arg1, s16 *, 0x9E);
                    if (M2C_FIELD(arg0, u16 *, 0x86) & 0x2000) {
                        M2C_FIELD(arg0, s32 *, 0x10C) = (s32) M2C_FIELD(arg0, s32 *, 0x28);
                    }
                    return 1;
                }
                /* Duplicate return node #14. Try simplifying control flow for better match */
                return 0;
            }
            return 2;
        }
        /* Duplicate return node #14. Try simplifying control flow for better match */
        return 0;
    }
    return 0;
}
