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

extern s32 *D_8015379C;
extern s32 *D_8015387C;
extern s16 D_80153A84;

void func_800E0158(void) {
    s32 temp_v1;

    temp_v1 = *D_8015379C;
    if (!(temp_v1 & 0x80) && (D_80153A84 < 3)) {
        *D_8015379C = temp_v1 | 0x80;
        *D_8015387C |= 0x80;
    }
}
