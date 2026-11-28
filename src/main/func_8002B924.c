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

extern s32 D_80053160;
extern s32 D_8008D500;
extern s32 D_8008D504;
extern s32 D_8008D508;
extern u32 D_8008D50C;

s32 func_8002B924(u32 arg0) {
    if ((u32) (D_8008D50C + 0xB8) < arg0) {
        if (D_80053160 != 0) {
            D_80053160 = 0;
            return D_8008D504;
        }
        goto block_7;
    }
    if (arg0 < (u32) D_8008D50C) {
        if (D_80053160 != 0) {
            D_80053160 = 0;
            return D_8008D508;
        }
        goto block_7;
    }
    D_80053160 = 1;
block_7:
    return D_8008D500;
}
