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

s32 func_800F0C50_ovl1(u8, s32, s32, s16);          /* extern */

void func_800F0D58_ovl1(void *arg0) {
    s32 temp_v0;
    s32 var_s1;
    u8 *var_s0;
    u8 var_a0;

    var_s0 = M2C_FIELD(arg0, u8 **, 0);
    var_a0 = *var_s0;
    var_s1 = 0;
    if (var_a0 != 0) {
        do {
            var_s0 += 1;
            temp_v0 = func_800F0C50_ovl1(var_a0, M2C_FIELD(arg0, s32 *, 4), var_s1, M2C_FIELD(arg0, s16 *, 0xC));
            var_a0 = *var_s0;
            var_s1 += temp_v0;
        } while (var_a0 != 0);
    }
}