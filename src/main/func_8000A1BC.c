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

M2C_UNK func_8000093C(s32);                         /* extern */
M2C_UNK func_80008214(u32);                         /* extern */
extern u32 D_8009EDD8;

void func_8000A1BC(void *arg0) {
    u32 temp_a0;

    temp_a0 = M2C_FIELD(arg0, u32 *, 0);
    if (temp_a0 != 0) {
        if ((temp_a0 >= (u32) D_8009EDD8) && (temp_a0 < (u32) (D_8009EDD8 + 0xDC0))) {
            func_80008214(temp_a0);
        }
        func_8000093C(M2C_FIELD(arg0, s32 *, 4));
        M2C_FIELD(arg0, s32 *, 4) = 0;
        M2C_FIELD(arg0, u32 *, 0) = 0U;
    }
}
