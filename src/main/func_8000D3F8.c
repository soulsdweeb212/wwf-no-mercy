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
M2C_UNK func_80001684(void *, M2C_UNK);             /* extern */

void func_8000D3F8(void *arg0, void *arg1) {
    s32 temp_a0;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_4;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a0_7;

    if (M2C_FIELD(arg1, u8 *, 0) != 0) {
        M2C_FIELD(arg1, u8 *, 0) = 0U;
        temp_a0 = M2C_FIELD(arg0, s32 *, 0x10);
        if (temp_a0 != 0) {
            func_8000093C(temp_a0);
            M2C_FIELD(arg0, s32 *, 0x10) = 0;
        }
        func_80001684(arg0, 0);
        temp_a0_2 = M2C_FIELD(arg1, s32 *, 0x10);
        if (temp_a0_2 != 0) {
            func_8000093C(temp_a0_2);
            M2C_FIELD(arg1, s32 *, 0x10) = 0;
            M2C_FIELD(arg1, s32 *, 0x14) = 0;
            M2C_FIELD(arg1, s32 *, 0x18) = 0;
            goto block_16;
        }
        temp_a0_3 = M2C_FIELD(arg1, s32 *, 0x14);
        if (temp_a0_3 != 0) {
            if (M2C_FIELD(arg1, s32 *, 0x30) == 0) {
                func_8000093C(temp_a0_3);
            }
            M2C_FIELD(arg1, s32 *, 0x14) = 0;
        }
        temp_a0_4 = M2C_FIELD(arg1, s32 *, 0x18);
        if (temp_a0_4 != 0) {
            if (M2C_FIELD(arg1, s32 *, 0x30) == 0) {
                func_8000093C(temp_a0_4);
            }
            M2C_FIELD(arg1, s32 *, 0x18) = 0;
        }
        temp_a0_5 = M2C_FIELD(arg1, s32 *, 0x1C);
        if (temp_a0_5 != 0) {
            if (M2C_FIELD(arg1, s32 *, 0x30) == 0) {
                func_8000093C(temp_a0_5);
            }
block_16:
            M2C_FIELD(arg1, s32 *, 0x1C) = 0;
        }
        temp_a0_6 = M2C_FIELD(arg1, s32 *, 0x20);
        if (temp_a0_6 != 0) {
            func_8000093C(temp_a0_6);
            M2C_FIELD(arg1, s32 *, 0x20) = 0;
        }
        temp_a0_7 = M2C_FIELD(arg1, s32 *, 0x24);
        if (temp_a0_7 != 0) {
            func_8000093C(temp_a0_7);
            M2C_FIELD(arg1, s32 *, 0x24) = 0;
        }
    }
}
