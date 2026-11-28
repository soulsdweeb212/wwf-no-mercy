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

M2C_UNK func_800FCEB4(M2C_UNK);                     /* extern */
M2C_UNK func_8010A084();                            /* extern */
extern void *D_8016B8E8;
extern s8 D_8016B9CE;

void func_80103A5C(void) {
    if (!(M2C_FIELD(D_8016B8E8, u8 *, 0xEE) & 6) && (D_8016B9CE != 2)) {
        func_8010A084();
    }
    func_800FCEB4(0);
}
