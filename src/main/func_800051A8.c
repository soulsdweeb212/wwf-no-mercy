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

M2C_UNK bzero(M2C_UNK *, M2C_UNK);          /* extern */
s32 func_80039010(M2C_UNK *, M2C_UNK, M2C_UNK, M2C_UNK *, s32); /* extern */
extern M2C_UNK D_80063270;
extern M2C_UNK D_80063330;
extern s8 D_8006334F;

void func_800051A8(void) {
    bzero(&D_80063330, 0x20);
    D_8006334F = 0;
    if (func_80039010(&D_80063270, 1, 0x4000, &D_80063330, 0x20) == 0) {
        bzero(&D_80063330, 0x20);
        D_8006334F = 0xA;
        func_80039010(&D_80063270, 1, 0, &D_80063330, 0x20);
    }
}
