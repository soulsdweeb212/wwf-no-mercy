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

extern s16 D_80153194;
extern s16 D_80153196;
extern s16 D_80153198;
extern s16 D_8015319A;
extern s32 D_8015319C;
extern s16 D_801531A0;

void func_800DB654(void) {
    D_801531A0 = -1;
    D_80153194 = -1;
    D_80153196 = 1;
    D_80153198 = 0xF0;
    D_8015319A = 0xB4;
    D_8015319C = 0;
}
