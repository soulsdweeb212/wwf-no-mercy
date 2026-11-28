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

M2C_UNK func_8000FE4C(M2C_UNK *, s32, s32, s32, s32); /* extern */
extern s16 D_80158F12;
extern u8 D_80158F13;
extern M2C_UNK D_80158F18;
extern s32 *D_80158F2C;

s32 func_800E5750(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 temp_v0;

    if (D_80158F12 < 0xFF) {
        temp_v0 = D_80158F12 + (arg3 & 0xFF);
        D_80158F12 = temp_v0;
        if (temp_v0 >= 0x100) {
            D_80158F12 = 0xFF;
        }
        func_8000FE4C(&D_80158F18, arg0 & 0xFF, arg1 & 0xFF, arg2 & 0xFF, (s32) D_80158F13);
        *D_80158F2C &= ~0x80;
        return 1;
    }
    return 0;
}
