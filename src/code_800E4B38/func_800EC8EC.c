#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK bcopy(s32, void *, M2C_UNK);        /* extern */

void func_800EC8EC(void *arg0, void *arg1) {
    M2C_FIELD(arg1, u8 *, 0x314) = (u8) M2C_FIELD(arg0, u8 *, 0x304);
    M2C_FIELD(arg1, u16 *, 0x316) = (u16) M2C_FIELD(arg0, u16 *, 0x306);
    M2C_FIELD(arg1, u16 *, 0x318) = (u16) M2C_FIELD(arg0, u16 *, 0x308);
    M2C_FIELD(arg1, u16 *, 0x31A) = (u16) M2C_FIELD(arg0, u16 *, 0x30A);
    M2C_FIELD(arg1, u16 *, 0x31C) = (u16) M2C_FIELD(arg0, u16 *, 0x30C);
    M2C_FIELD(arg1, u16 *, 0x31E) = (u16) M2C_FIELD(arg0, u16 *, 0x30E);
    bcopy(M2C_FIELD(arg0, s32 *, 0x310), arg1 + 0x320, 0x24);
}
