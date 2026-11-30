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

s32 func_801091F0_ovl3();                           /* extern */
s32 func_8010BDF0_ovl3(s32);                        /* extern */
extern M2C_UNK D_800A9478;

s32 func_8010B1C8_ovl3(s32 arg0) {
    s32 var_v0;

    if (func_801091F0_ovl3() == 0xE) {
        return -(arg0 >= 5) & 5;
    }
    if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2) {
        return arg0 & ~1;
    }
    var_v0 = arg0;
    if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 0x10000) {
        if (M2C_FIELD(&D_800A9478, s16 *, 0x114) < 5) {
            return arg0;
        }
        var_v0 = func_8010BDF0_ovl3(arg0) & 0xFF;
        /* Duplicate return node #9. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}