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

M2C_UNK func_8001C484();                            /* extern */
M2C_UNK func_80020940();                            /* extern */
M2C_UNK func_800230E4();                            /* extern */
extern s8 D_8007D796;
extern s8 D_8007D797;

void func_8001B39C(void) {
    if (D_8007D796 != 0) {
        func_8001C484();
    }
    if (D_8007D797 != 0) {
        func_80020940();
    }
    func_800230E4();
}
