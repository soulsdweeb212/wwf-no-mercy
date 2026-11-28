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
M2C_UNK func_8000A1BC(s32 *);                       /* extern */
M2C_UNK func_8000A280();                            /* extern */
extern s32 D_80091C84;
extern s32 D_8009EDD8;

void func_8000A5C4(void) {
    s32 *temp_a0;
    s32 var_s0;
    s32 var_s1;

    func_8000A280();
    var_s1 = 0;
    var_s0 = 0;
    do {
        temp_a0 = var_s0 + D_80091C84;
        var_s1 += 1;
        if (*temp_a0 != 0) {
            func_8000A1BC(temp_a0);
        }
        var_s0 += 0x1C;
    } while (var_s1 < 0x80);
    func_8000093C(D_8009EDD8);
    func_8000093C(D_80091C84);
}
