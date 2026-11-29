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

M2C_UNK func_800EB6D4(void *, M2C_UNK);             /* extern */
s32 func_801381E0();                                /* extern */
extern s32 D_80097EC0;
extern s32 D_800A9950;

s32 func_801380F8(void *arg0) {
    u8 temp_v1;

    if (M2C_FIELD(arg0, s32 *, 0x14) == 1) {
        if ((D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40)) {
            if (func_801381E0() != 0) {
                func_800EB6D4(arg0, 0x95);
                return 1;
            }
            goto block_13;
        }
        /* Duplicate return node #14. Try simplifying control flow for better match */
        return 0;
    }
    if (D_80097EC0 & 0x2000) {
        temp_v1 = M2C_FIELD(arg0, u8 *, 0xE9);
        if (!(temp_v1 & 0x10)) {
            if (temp_v1 & 0x20) {
                if (M2C_FIELD(arg0, s16 *, 0xCC) != 0) {
                    return 0;
                }
                goto block_12;
            }
            if (M2C_FIELD(arg0, s16 *, 0xCC) == 2) {
block_12:
                func_800EB6D4(arg0, 0x95);
                M2C_FIELD(arg0, s32 *, 0x18) = 2;
                return 1;
            }
block_13:
            /* Duplicate return node #14. Try simplifying control flow for better match */
            return 0;
        }
    }
    return 0;
}
