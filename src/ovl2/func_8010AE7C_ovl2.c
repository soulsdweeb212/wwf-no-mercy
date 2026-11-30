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

M2C_UNK func_800E1FE0_ovl1(M2C_UNK, s32);           /* extern */
M2C_UNK func_80108954_ovl2();                       /* extern */
extern M2C_UNK D_800A9478;
extern M2C_UNK D_80106620;

void func_8010AE7C_ovl2(s32 arg0) {
    s32 var_s0;

    if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 1) {
        var_s0 = arg0 + 0x18;
    } else {
        var_s0 = arg0 + 0x1A;
        if (!(M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2)) {
            var_s0 = arg0 + 0x1E;
        }
    }
    *(M2C_UNK *)((u8 *)&D_80106620 + (arg0 * 4)) = -2;
    func_80108954_ovl2();
    func_800E1FE0_ovl1(0, var_s0);
}