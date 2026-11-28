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

s32 func_8000BC10(s32);                             /* extern */
s32 func_8000BD18(s32);                             /* extern */
M2C_UNK func_8000E784(void *, M2C_UNK);             /* extern */

void func_8000CA58(void *arg0, s32 arg1, s32 arg2) {
    M2C_FIELD(arg0, s32 *, 0x20) = func_8000BD18(arg1 & 0xFFFF);
    M2C_FIELD(arg0, s32 *, 0x24) = func_8000BC10(arg2 & 0xFFFF);
    func_8000E784(arg0, 0);
}
