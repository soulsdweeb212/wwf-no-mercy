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

M2C_UNK func_8010AC98_ovl3();                       /* extern */
s32 func_8010ACD4_ovl3(s32);                        /* extern */
M2C_UNK func_8011298C_ovl3(s32, s32);               /* extern */
extern M2C_UNK D_800A9478;

void func_8010AD64_ovl3(s32 arg0) {
    s32 temp_s0;
    s32 temp_s0_2;

    if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2) {
        temp_s0 = arg0 * 2;
        temp_s0_2 = func_8010ACD4_ovl3(temp_s0);
        func_8011298C_ovl3(temp_s0_2, func_8010ACD4_ovl3(temp_s0 | 1));
        return;
    }
    func_8010AC98_ovl3();
}