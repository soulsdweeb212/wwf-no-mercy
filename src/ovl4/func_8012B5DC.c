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

M2C_UNK func_800EB6D4(s32, M2C_UNK);                /* extern */
s32 func_8012A400(s32);                             /* extern */
s32 func_8012F660(void *, M2C_UNK);                 /* extern */
M2C_UNK func_8012F848(s32, M2C_UNK, M2C_UNK);       /* extern */

void func_8012B5DC(void *arg0) {
    if (func_8012A400(M2C_FIELD(arg0, s32 *, 0x2C)) == 0) {
        func_8012F848(M2C_FIELD(arg0, s32 *, 0x2C), 0x32C1, 6);
        if (func_8012F660(arg0, 0) != 0) {
            func_800EB6D4(M2C_FIELD(arg0, s32 *, 0x2C), 0xB7);
        }
    }
}
