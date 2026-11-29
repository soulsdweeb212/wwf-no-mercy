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

M2C_UNK func_800F1EA4();                            /* extern */
s32 func_800F2428();                                /* extern */
s32 func_800F2B04();                                /* extern */
M2C_UNK func_800FCEB4(M2C_UNK);                     /* extern */
extern f64 D_8014F830;
extern void *D_80159618;
extern void *D_8015A6F0;
extern void *D_8016B8E8;

void func_800FC75C(void) {
    if (M2C_FIELD(D_8016B8E8, u8 *, 0xEE) & 4) {
        if (D_8014F830 < (f64) M2C_FIELD(D_8015A6F0, f32 *, 0x60)) {
            func_800FCEB4(0x3A);
            return;
        }
        func_800FCEB4(2);
        return;
    }
    if ((func_800F2B04() == 0) && (!(M2C_FIELD(D_80159618, u8 *, 0xEE) & 4) || (func_800F2428() == 0))) {
        func_800F1EA4();
    }
}
