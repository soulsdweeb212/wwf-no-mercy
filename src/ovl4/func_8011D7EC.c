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

extern s32 D_80097EC0;

void func_8011D7EC(void *arg0) {
    u8 temp_a1;
    u8 temp_a2;

    temp_a2 = M2C_FIELD(arg0, u8 *, 0xE9);
    if (temp_a2 & 2) {
        temp_a1 = M2C_FIELD(arg0, u8 *, 0xF1);
        if ((temp_a1 & 2) && (M2C_FIELD(arg0, s16 *, 0xAC) < 0xF9) && (!(D_80097EC0 & 0x400000) || (temp_a2 & 8))) {
            M2C_FIELD(arg0, u8 *, 0xF1) = (u8) (temp_a1 & 0xFD);
        }
    }
}
