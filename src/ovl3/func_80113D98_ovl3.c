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

void func_80113D98_ovl3(void *arg0, s8 arg1) {
    s32 var_v0;
    void *var_a0;

    var_a0 = arg0;
    var_v0 = 3;
    do {
        M2C_FIELD(var_a0, s8 *, 0xF) = arg1;
        var_v0 -= 1;
        var_a0 += 0x10;
    } while (var_v0 >= 0);
}