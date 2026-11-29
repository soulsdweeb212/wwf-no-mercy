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

M2C_UNK func_8000093C(s32);                         /* extern */
M2C_UNK func_8000A1BC(s32);                         /* extern */

void func_800DF570_ovl1(void *arg0) {
    if (M2C_FIELD(arg0, s32 *, 0) >= 0) {
        if (!(M2C_FIELD(arg0, s32 *, 0xC) & 1)) {
            func_8000093C(M2C_FIELD(arg0, s32 *, 4));
        }
    } else {
        func_8000A1BC(M2C_FIELD(arg0, s32 *, 4));
    }
    M2C_FIELD(arg0, s32 *, 0) = -1;
    M2C_FIELD(arg0, s32 *, 0xC) = 0;
    M2C_FIELD(arg0, s32 *, 4) = 0;
}