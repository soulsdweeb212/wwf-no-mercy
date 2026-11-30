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

extern void *D_80155628;

void *func_80108664_ovl3(void) {
    s32 var_a0;
    void *var_v1;

    var_a0 = 0;
    var_v1 = D_80155628;
loop_1:
    if (M2C_FIELD(var_v1, s32 *, 0x120) != 0) {
        var_a0 += 1;
        var_v1 += 0x128;
        if (var_a0 >= 0x60) {
            return NULL;
        }
        goto loop_1;
    }
    return var_v1;
}