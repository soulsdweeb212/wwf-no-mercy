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

s32 func_80138B14(s16);                             /* extern */
extern void *D_8015A6F0;
extern void *D_8016B8E8;

s32 func_800FBEB4(void) {
    s32 temp_v1;

    if (func_80138B14(M2C_FIELD(D_8016B8E8, s16 *, 0x9E)) == 0) {
        temp_v1 = M2C_FIELD(D_8016B8E8, s32 *, 0x60);
        if (temp_v1 >= 0) {
            if (temp_v1 < 2) {
                if ((u16) M2C_FIELD(D_8016B8E8, s16 *, 0x9E) & 2) {
                    return M2C_FIELD(D_8015A6F0, s16 *, 0x40) != 0;
                }
                goto block_8;
            }
            if (temp_v1 < 4) {
                if (!((u16) M2C_FIELD(D_8016B8E8, s16 *, 0x9E) & 2)) {
                    return M2C_FIELD(D_8015A6F0, s16 *, 0x40) != 2;
                }
                goto block_8;
            }
            /* Duplicate return node #9. Try simplifying control flow for better match */
            return 0;
        }
    }
block_8:
    return 0;
}
