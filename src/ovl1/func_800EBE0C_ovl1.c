#include "common.h"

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

extern M2C_UNK D_80097EC0;

void func_800EBE0C_ovl1(s32 arg0, s32 arg1) {
    u16 temp_v1;
    u8 temp_a0;

    temp_v1 = arg0 & 0xFFF;
    if (temp_v1 != M2C_FIELD(&D_80097EC0, u16 *, 0x30)) {
        M2C_FIELD(&D_80097EC0, u16 *, 0x34) = (u16) M2C_FIELD(&D_80097EC0, u16 *, 0x30);
        M2C_FIELD(&D_80097EC0, u16 *, 0x30) = temp_v1;
        temp_a0 = M2C_FIELD(&D_80097EC0, u8 *, 0x3E);
        M2C_FIELD(&D_80097EC0, u8 *, 0x3E) = (u8) ((arg0 >> 0xC) & 3);
        M2C_FIELD(&D_80097EC0, u8 *, 0x40) = temp_a0;
        if (((M2C_FIELD(&D_80097EC0, u8 *, 0x11) == 1) | (M2C_FIELD(&D_80097EC0, u8 *, 0x11) == 6)) != 0) {
            M2C_FIELD(&D_80097EC0, s16 *, 0x32) = (s16) (arg1 & 0xFFF);
            M2C_FIELD(&D_80097EC0, s8 *, 0x3F) = (s8) ((arg1 >> 0xC) & 3);
        }
    }
}