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

s32 func_8003A050(M2C_UNK *, u16, s32, void *, void *); /* extern */
extern M2C_UNK D_80104B60;
extern s32 D_80104BC8;

void func_800E51EC_ovl1(void *arg0) {
    D_80104BC8 = func_8003A050(&D_80104B60, M2C_FIELD(arg0, u16 *, 8), M2C_FIELD(arg0, s32 *, 4), arg0 + 0xE, arg0 + 0xA);
}