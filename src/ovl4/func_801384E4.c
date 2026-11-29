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

M2C_UNK func_800EB5E0(void *, M2C_UNK);             /* extern */

void func_801384E4(void *arg0, void *arg1, s32 arg2) {
    M2C_UNK var_a1;
    M2C_UNK var_a1_2;

    var_a1 = 0x93;
    if (M2C_FIELD(arg0, u8 *, 0xE9) & 0x10) {
        var_a1 = 0x94;
    }
    func_800EB5E0(arg0, var_a1);
    var_a1_2 = 0x94;
    M2C_FIELD(arg0, u16 *, 0x80) = (u16) (M2C_FIELD(arg0, u16 *, 0x80) | 1);
    if (M2C_FIELD(arg0, u8 *, 0xE9) & 0x10) {
        var_a1_2 = 0x93;
    }
    func_800EB5E0(arg1, var_a1_2);
    M2C_FIELD(arg1, u16 *, 0x80) = (u16) (M2C_FIELD(arg1, u16 *, 0x80) | 1);
    M2C_FIELD(arg1, u16 *, 0x88) = (u16) (M2C_FIELD(arg1, u16 *, 0x88) | 2);
    if (arg2 != 0) {
        M2C_FIELD(arg0, s32 *, 0x18) = 2;
        M2C_FIELD(arg1, s32 *, 0x18) = 2;
    }
}
