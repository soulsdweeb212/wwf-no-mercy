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

void *func_80130004_ovl3(s16, s32);                 /* extern */
extern M2C_UNK D_800A9478;

u8 func_80130124_ovl3(s32 arg0) {
    return M2C_FIELD(func_80130004_ovl3(M2C_FIELD(&D_800A9478, s16 *, 0x112), arg0), u8 *, 3);
}