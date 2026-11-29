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

extern s16 D_801531A4;
extern s16 D_801531A6;
extern s16 D_801531A8;
extern s16 D_801531AA;
extern s32 D_801531AC;
extern s8 D_801531B0;
extern s16 D_801532B0;
extern s16 D_801532B2;

void func_800DB954(void) {
    D_801531A6 = 1;
    D_801531A8 = 0xF0;
    D_801531AA = 0x8C;
    D_801531A4 = -1;
    D_801531AC = 0;
    D_801531B0 = 0;
    D_801532B2 = -1;
    D_801532B0 = 0;
}
