#include "common.h"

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

M2C_UNK func_800E49B0_ovl1();                       /* extern */
M2C_UNK func_800E883C_ovl1(M2C_UNK);                /* extern */
s32 func_800E88AC_ovl1(M2C_UNK, M2C_UNK);           /* extern */
extern M2C_UNK D_800A84F0;
extern s32 D_80104C04;

void func_800E98A0_ovl1(void) {
    s32 temp_v0;

    func_800E883C_ovl1(0x10);
    D_80104C04 = 1;
    temp_v0 = func_800E88AC_ovl1(0xF5C2, 7);
    if (temp_v0 != -1) {
        if (temp_v0 == 1) {
            func_800E49B0_ovl1();
            goto block_3;
        }
    } else {
block_3:
        M2C_FIELD(&D_800A84F0, s32 *, 0x23C) = 0x52;
    }
}