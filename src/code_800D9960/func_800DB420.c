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

M2C_UNK func_8000F3B0(void **, void *, M2C_UNK, M2C_UNK, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32); /* extern */

void func_800DB420(void **arg0, void *arg1, s32 arg2, s32 arg3, f32 arg4) {
    void *sp38;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v1;

    temp_v0 = *arg0;
    sp38 = temp_v0 + 8;
    M2C_FIELD(temp_v0, s32 *, 0) = 0xFD100000;
    M2C_FIELD(temp_v0, s32 *, 4) = (s32) (arg2 - 0x80000000);
    sp38 = temp_v0 + 0x10;
    M2C_FIELD(temp_v0, s32 *, 8) = 0xE8000000;
    M2C_FIELD(temp_v0, s32 *, 0xC) = 0;
    sp38 = temp_v0 + 0x18;
    M2C_FIELD(temp_v0, s32 *, 0x14) = 0x07000000;
    M2C_FIELD(temp_v0, s32 *, 0x10) = 0xF5000100;
    sp38 = temp_v0 + 0x20;
    M2C_FIELD(temp_v0, s32 *, 0x18) = 0xE6000000;
    M2C_FIELD(temp_v0, s32 *, 0x1C) = 0;
    sp38 = temp_v0 + 0x28;
    M2C_FIELD(temp_v0, s32 *, 0x20) = 0xF0000000;
    M2C_FIELD(temp_v0, s32 *, 0x24) = 0x0703C000;
    sp38 = temp_v0 + 0x30;
    M2C_FIELD(temp_v0, s32 *, 0x28) = 0xE7000000;
    M2C_FIELD(temp_v0, s32 *, 0x2C) = 0;
    func_8000F3B0(&sp38, arg1 + 0x80000008, 2, 0, M2C_FIELD(arg1, u8 *, 0) + 1, M2C_FIELD(arg1, u8 *, 1) + 1, 0x80, 0x10, 0, 0, (s32) M2C_FIELD(arg1, u8 *, 0), M2C_FIELD(arg1, u8 *, 1) + 1, arg3, arg4);
    temp_v0_2 = sp38;
    temp_v1 = temp_v0_2 + 8;
    sp38 = temp_v1;
    M2C_FIELD(temp_v0_2, s32 *, 0) = 0xE7000000;
    M2C_FIELD(temp_v0_2, s32 *, 4) = 0;
    *arg0 = temp_v1;
}
