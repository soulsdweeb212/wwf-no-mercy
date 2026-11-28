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

M2C_UNK func_800DCC74(M2C_UNK *);                   /* extern */
extern M2C_UNK D_80144890;
extern s16 D_80154630;
extern s16 D_80154632;
extern s16 D_80154634;

void func_800DDA6C(void) {
    if (D_80154632 != D_80154634) {
        D_80154634 = D_80154632;
        func_800DCC74(&D_80144890);
        D_80154630 = 0;
    }
}
