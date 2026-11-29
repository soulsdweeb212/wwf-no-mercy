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
extern M2C_UNK D_800A10CC;
extern M2C_UNK D_800A84F0;
extern M2C_UNK D_800A9358;
extern M2C_UNK D_800A93C8;

void func_800E91A0_ovl1(s32 arg0, s32 arg1) {
    M2C_FIELD(&D_800A84F0, s32 *, 0x23C) = 0x46;
    M2C_FIELD(&D_8009ED0C, s32 *, 0xC) = 0;
    M2C_FIELD(&D_800A93C8, s32 *, 0x50) = 0;
    M2C_FIELD(&D_800A10CC, s32 *, 8) = arg1;
    M2C_FIELD(&D_800A9358, s32 *, 0x6C) = arg0;
}