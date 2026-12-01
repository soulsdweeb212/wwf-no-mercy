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

s32 func_801250C4(void *arg0, s32 arg1) {
    s32 temp_v1;
    s32 var_a1;

    var_a1 = arg1;
    temp_v1 = M2C_FIELD(arg0, s32 *, 0x74);
    if (temp_v1 & 0x02000000) {
        if (temp_v1 & 0x100000) {
            var_a1 = 0x3116;
        }
        if (temp_v1 & 0x200000) {
            var_a1 = 0x3118;
        }
        if (temp_v1 & 0x400000) {
            var_a1 = 0x311A;
        }
        if (temp_v1 & 0x800000) {
            var_a1 = 0x311C;
        }
        if (temp_v1 & 0x01000000) {
            var_a1 = 0x311E;
        }
    } else {
        if (temp_v1 & 0x100000) {
            var_a1 = 0x3115;
        }
        if (temp_v1 & 0x200000) {
            var_a1 = 0x3117;
        }
        if (temp_v1 & 0x400000) {
            var_a1 = 0x3119;
        }
        if (temp_v1 & 0x800000) {
            var_a1 = 0x311B;
        }
        if (temp_v1 & 0x01000000) {
            var_a1 = 0x311D;
        }
    }
    if (M2C_FIELD(arg0, s16 *, 0xAA) < 0x64) {
        var_a1 += 0xE;
    }
    return var_a1;
}