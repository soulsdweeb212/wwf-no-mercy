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
s32 func_8012E0DC(s32);                             /* extern */
s32 func_8012E294(s32, s32);                        /* extern */
s32 func_8012EA9C(M2C_UNK *, M2C_UNK *);            /* extern */
extern M2C_UNK D_801453CC;
extern void *D_80159618;
extern M2C_UNK D_80159674;
extern void *D_8015A6F0;
extern M2C_UNK D_8016B9C0;

s32 func_800F2B04(void) {
    s32 var_v0;

    var_v0 = 0;
    if (M2C_FIELD(D_80159618, u8 *, 0xEF) & 1) {
        var_v0 = 0;
        if (M2C_FIELD(D_8015A6F0, s32 *, 0x48) == 2) {
            var_v0 = 0;
            if (func_8012E0DC(func_8012E294(func_8012EA9C(&D_8016B9C0, &D_80159674), M2C_FIELD(D_80159618, s32 *, 0x10C))) < 0xAA) {
                if (func_8012E040(M2C_FIELD(D_8015A6F0, s32 *, 0x20)) != 0) {
                    func_800FCEB4(0x5F);
                    return 1;
                }
                func_800FCFA4(&D_801453CC);
                var_v0 = 1;
                /* Duplicate return node #6. Try simplifying control flow for better match */
                return var_v0;
            }
        }
    }
    return var_v0;
}
