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

M2C_UNK func_80134314_ovl3(s32);                    /* extern */
extern void *D_80159BD4;

void func_8013437C_ovl3(void) {
    s32 var_s0;
    void *var_s1;

    var_s1 = D_80159BD4;
    var_s0 = 0;
    do {
        M2C_FIELD(var_s1, s16 *, 0x62) = 1;
        func_80134314_ovl3(var_s0);
        var_s0 += 1;
        var_s1 += 0x88;
    } while (var_s0 < 4);
}