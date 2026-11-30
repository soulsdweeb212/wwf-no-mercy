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

extern s16 D_80159A8C;
extern s16 D_80159A92;
extern void *D_80159A9C;

s32 func_80133120_ovl3(void) {
    D_80159A92 = 0;
    M2C_FIELD(D_80159A9C, u16 *, 0x4A) = (u16) (M2C_FIELD(D_80159A9C, u16 *, 0x4A) & 0xFFF0);
    M2C_FIELD(D_80159A9C, u16 *, 0xD2) = (u16) (M2C_FIELD(D_80159A9C, u16 *, 0xD2) & 0xFFF0);
    M2C_FIELD(D_80159A9C, u16 *, 0x15A) = (u16) (M2C_FIELD(D_80159A9C, u16 *, 0x15A) & 0xFFF0);
    M2C_FIELD(D_80159A9C, u16 *, 0x1E2) = (u16) (M2C_FIELD(D_80159A9C, u16 *, 0x1E2) | 1);
    D_80159A8C = 0;
    return 0x13;
}