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

M2C_UNK func_8001A7B0(s16, s16, void *);            /* extern */

void func_80142AE4(void *arg0, void *arg1) {
    if ((M2C_FIELD(arg0, u8 *, 0x2F4) != 0) && (M2C_FIELD(arg0, s16 *, 0xA4) == (M2C_FIELD(arg0, u8 *, 0x2F5) + 7))) {
        func_8001A7B0(M2C_FIELD(arg1, s16 *, 0x9E), M2C_FIELD(arg0, s16 *, 0x3E), arg0);
    }
}
