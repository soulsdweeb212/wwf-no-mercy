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
s32 func_8012EA9C(void *, s32);                     /* extern */

void func_801225CC(void *arg0, s32 arg1) {
    s32 temp_v0;

    M2C_FIELD(arg0, u16 *, 0x8A) = (u16) (M2C_FIELD(arg0, u16 *, 0x8A) & 0xFFF9);
    temp_v0 = func_8012EA9C(arg0 + 0x120, arg1 + 0x120);
    if (func_8012E0DC(func_8012E294(M2C_FIELD(arg0, s32 *, 0x10C), temp_v0)) >= 0x400) {
        M2C_FIELD(arg0, u16 *, 0x8A) = (u16) (M2C_FIELD(arg0, u16 *, 0x8A) | 2);
    }
    if (func_8012E294(M2C_FIELD(arg0, s32 *, 0x10C), temp_v0) < 0) {
        M2C_FIELD(arg0, u16 *, 0x8A) = (u16) (M2C_FIELD(arg0, u16 *, 0x8A) | 4);
    }
}
