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

s32 func_800E17C0_ovl1(void *arg0) {
    s32 var_a1;
    void *var_a0;

    var_a0 = arg0;
    var_a1 = 0;
    if (M2C_FIELD(var_a0, s16 *, 2) != 0x7FFF) {
        do {
            var_a0 += 4;
            var_a1 += 1;
        } while (M2C_FIELD(var_a0, s16 *, 2) != 0x7FFF);
    }
    return var_a1;
}