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

M2C_UNK func_8000093C(s32);                         /* extern */

void func_8000DD30(void *arg0) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;

    if (M2C_FIELD(arg0, s32 *, 4) != 0) {
        temp_a0 = M2C_FIELD(arg0, s32 *, 8);
        M2C_FIELD(arg0, s32 *, 4) = 0;
        if (temp_a0 != 0) {
            func_8000093C(temp_a0);
            M2C_FIELD(arg0, s32 *, 8) = 0;
        }
        temp_a0_2 = M2C_FIELD(arg0, s32 *, 0xC);
        if (temp_a0_2 != 0) {
            func_8000093C(temp_a0_2);
            M2C_FIELD(arg0, s32 *, 0xC) = 0;
        }
        temp_a0_3 = M2C_FIELD(arg0, s32 *, 0x10);
        if (temp_a0_3 != 0) {
            func_8000093C(temp_a0_3);
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
        }
    }
}
