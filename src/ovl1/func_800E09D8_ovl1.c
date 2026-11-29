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

M2C_UNK func_800E0230_ovl1(s32 *, s32, u16, s32, s32); /* extern */
void *func_800E0660_ovl1(M2C_UNK, s32 *, s32 *);    /* extern */

void *func_800E09D8_ovl1(s32 *arg0, M2C_UNK arg1) {
    s32 sp18;
    s32 sp1C;
    s32 sp20;
    void *temp_v0;

    sp20 = *arg0;
    temp_v0 = func_800E0660_ovl1(arg1, &sp18, &sp1C);
    func_800E0230_ovl1(&sp20, M2C_FIELD(temp_v0, u8 *, 8) == 8, M2C_FIELD(temp_v0, u16 *, 4), sp18, sp1C);
    *arg0 = sp20;
    return temp_v0;
}