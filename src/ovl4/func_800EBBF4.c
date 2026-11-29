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

void func_800EBBF4(void *arg0, void *arg1) {
    s32 temp_v1;

    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(arg0, f32 *, 0x120);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(arg0, f32 *, 0x128);
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x60);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(arg1, f32 *, 8) = 265.0f;
        return;
    case 1:
        M2C_FIELD(arg1, f32 *, 0) = 265.0f;
        return;
    case 2:
        M2C_FIELD(arg1, f32 *, 8) = -265.0f;
        return;
    case 3:
        M2C_FIELD(arg1, f32 *, 0) = -265.0f;
        return;
    }
}
