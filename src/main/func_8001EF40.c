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

M2C_UNK func_8000D3F8(M2C_UNK *, M2C_UNK *);        /* extern */
extern M2C_UNK D_800771D0;
extern M2C_UNK D_80077C20;
extern s32 D_80077EC0;

void func_8001EF40(void) {
    M2C_UNK *var_s1;
    M2C_UNK *var_s0;
    unsigned var_s2;

    if (D_80077EC0) {
        register var_s2 = 0;
        register var_s1 = &D_80077C20;
        register var_s0 = &D_800771D0;
        do {
            func_8000D3F8(var_s0, var_s1);
            var_s1 += 0x34;
            var_s2 += 1;
            var_s0 += 0xDC;
        } while (0xCU > var_s2);
    }
}
