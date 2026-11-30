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

extern M2C_UNK D_8009ED0C;
extern M2C_UNK D_800BD4D0;

void func_80106830_ovl5(void) {
    M2C_FIELD(&D_800BD4D0, s8 *, 0xD0) = 0x1E;
    M2C_FIELD(&D_8009ED0C, s32 *, 0x10) = 4;
}