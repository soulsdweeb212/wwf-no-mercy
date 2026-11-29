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

M2C_UNK func_8000A5C4();                            /* extern */
M2C_UNK func_800DB698();                            /* extern */
M2C_UNK func_800DB9A8();                            /* extern */
extern s32 D_801520C0;

void func_800DBD10(void) {
    D_801520C0 = 0;
    func_800DB698();
    func_800DB9A8();
    func_8000A5C4();
}
