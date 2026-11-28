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

s32 func_80003E90(s16);                             /* extern */
s16 func_80003EA4(s16);                             /* extern */
extern s16 D_80062FE6;
extern s16 D_80062FE8;

s16 func_80003F3C(void) {
    s16 temp_v0;

    temp_v0 = func_80003EA4((s16) (func_80003E90(D_80062FE6) + 1));
    D_80062FE8 = temp_v0;
    return temp_v0;
}
