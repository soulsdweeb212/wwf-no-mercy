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

M2C_UNK func_80001E08(void *, s32, void *);         /* extern */
M2C_UNK bcopy(void *, void *, M2C_UNK);     /* extern */

void func_80002268(void *arg0) {
    s32 temp_a1;
    void *temp_a0;
    void *temp_a0_2;
    void *var_s0;

    var_s0 = arg0;
    if (var_s0 != NULL) {
        do {
            temp_a1 = M2C_FIELD(var_s0, s32 *, 0);
            temp_a0 = var_s0 + 0x1C;
            if (temp_a1 == 0) {
                bcopy(temp_a0, var_s0 + 0x5C, 0x40);
            } else {
                func_80001E08(temp_a0, temp_a1 + 0x5C, var_s0 + 0x5C);
            }
            temp_a0_2 = M2C_FIELD(var_s0, void **, 4);
            if (temp_a0_2 != NULL) {
                func_80002268(temp_a0_2);
            }
            var_s0 = M2C_FIELD(var_s0, void **, 8);
        } while (var_s0 != NULL);
    }
}
