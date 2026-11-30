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

M2C_UNK func_800E6AB8_ovl1(s32);                    /* extern */
extern s32 D_800F6364;
extern s32 D_80106128;

void func_8010FCB4_ovl2(s32 arg0) {
    void *temp_s1;

    temp_s1 = D_80106128 + (arg0 * 0x318);
    do {
        D_800F6364 = 0;
        func_800E6AB8_ovl1(arg0);
    } while (M2C_FIELD(temp_s1, s16 *, 0x2FC) != 0);
}