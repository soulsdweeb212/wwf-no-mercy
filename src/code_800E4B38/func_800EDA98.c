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

void func_800EDA98(void *arg0) {
    void *temp_a1;

    temp_a1 = M2C_FIELD(arg0, void **, 0x30);
    if ((u32) (M2C_FIELD(temp_a1, s32 *, 0x14) - 0x31) < 2U) {
        M2C_FIELD(temp_a1, u16 *, 0xB4) = (u16) (M2C_FIELD(temp_a1, u16 *, 0xB4) + M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), u8 *, 0x2EC));
    }
}
