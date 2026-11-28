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

extern f64 D_80055BD0;
extern s32 D_8006A220;

f32 func_80011A78(s32 arg0) {
    return (f32) ((f64) (f32) (M2C_FIELD((((s32) (arg0 << 0x10) >> 0xE) + D_8006A220 + 0xFFFF0000), u16 *, 0x489C) & 0x3FF) * D_80055BD0);
}
