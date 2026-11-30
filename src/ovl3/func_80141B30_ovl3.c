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

void *func_80141A78_ovl3(M2C_UNK, s32);             /* extern */
extern s32 D_8015B898;

s8 func_80141B30_ovl3(void) {
    return M2C_FIELD(func_80141A78_ovl3(0xD, D_8015B898), s8 *, 2);
}