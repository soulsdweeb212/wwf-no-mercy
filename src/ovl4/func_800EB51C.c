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

M2C_UNK func_800EB6D4(void *, M2C_UNK);             /* extern */
M2C_UNK func_8012F848(void *, M2C_UNK, M2C_UNK);    /* extern */

void func_800EB51C(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_v1;
    u16 temp_a0;
    void *temp_s0;

    temp_s0 = M2C_FIELD(arg0, void **, 0x2C);
    temp_v1 = M2C_FIELD(temp_s0, s32 *, 0x18);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_s0, s32 *, 0x10C) = 0;
        M2C_FIELD(temp_s0, s32 *, 0xFC) = 0;
        M2C_FIELD(temp_s0, s32 *, 0x104) = 0;
        M2C_FIELD(temp_s0, f32 *, 0x100) = 90.0f;
        temp_a0 = M2C_FIELD(arg0, u16 *, 0x20);
        var_a1 = 0x30CB;
        if (temp_a0 & 0x800) {
            var_a1 = 0x30D0;
        }
        if (temp_a0 & 0x100) {
            var_a1 = 0x30D5;
        }
        if (temp_a0 & 0x400) {
            var_a1 = 0x30DA;
        }
        if (temp_a0 & 0x200) {
            var_a1 = 0x30DA;
        }
        func_8012F848(temp_s0, var_a1, 0);
        M2C_FIELD(temp_s0, s32 *, 0x18) = (s32) (M2C_FIELD(temp_s0, s32 *, 0x18) + 1);
        return;
    case 1:
        if (M2C_FIELD(temp_s0, s16 *, 0xA2) <= 0) {
            func_800EB6D4(temp_s0, 1);
        }
        return;
    }
}
