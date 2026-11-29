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
M2C_UNK func_800FCFA4(M2C_UNK *);                   /* extern */
s32 func_8012E040(s32);                             /* extern */
extern M2C_UNK D_801456F4;
extern M2C_UNK D_80145708;
extern f64 D_8014F170;
extern void *D_8015A6F0;
extern void *D_8016B8E8;

void func_800F7508(void) {
    M2C_UNK *var_a0;

    if (M2C_FIELD(D_8016B8E8, u8 *, 0xEE) & 2) {
        func_800FCEB4(0x32);
        return;
    }
    if (D_8014F170 < (f64) M2C_FIELD(D_8015A6F0, f32 *, 0x60)) {
        if (func_8012E040(M2C_FIELD(D_8015A6F0, s32 *, 0x20)) != 0) {
            var_a0 = &D_801456F4;
            goto block_7;
        }
    } else if (func_8012E040(M2C_FIELD(D_8015A6F0, s32 *, 0x20)) != 0) {
        var_a0 = &D_80145708;
block_7:
        func_800FCFA4(var_a0);
    }
}
