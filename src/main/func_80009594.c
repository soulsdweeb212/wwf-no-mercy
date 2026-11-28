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

extern M2C_UNK D_80055B00;
extern M2C_UNK D_80055B08;
extern M2C_UNK D_80055B0C;
extern M2C_UNK D_80055B14;
extern M2C_UNK D_80055B18;
extern M2C_UNK D_80055B1C;
extern M2C_UNK D_80055B24;

M2C_UNK *func_80009594(s32 arg0) {
    s32 temp_a0;

    temp_a0 = arg0 & 0x8C0;
    switch (temp_a0) {                              /* irregular */
    case 0x40:
        return &D_80055B00;
    case 0x80:
        return &D_80055B08;
    case 0xC0:
        return &D_80055B0C;
    case 0x8C0:
        return &D_80055B14;
    case 0x800:
        return &D_80055B18;
    case 0x840:
        return &D_80055B1C;
    default:
        return &D_80055B24;
    }
}
