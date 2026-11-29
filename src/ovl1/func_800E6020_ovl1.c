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

M2C_UNK func_800E5D74_ovl1(void *, M2C_UNK);        /* extern */
extern u8 D_800A11AC[];

void func_800E6020_ovl1(s32 arg0, void *arg1, s32 arg2) {
    void *temp_v1;

    temp_v1 = (arg0 * 0xB24) + D_800A11AC;
    M2C_FIELD(arg1, f32 *, 0) = (f32) M2C_FIELD(temp_v1, f32 *, 0x54);
    M2C_FIELD(arg1, f32 *, 8) = (f32) M2C_FIELD(temp_v1, f32 *, 0x5C);
    if (arg2 > 0) {
        func_800E5D74_ovl1(arg1, 0);
        return;
    }
    if (arg2 < 0) {
        M2C_FIELD(arg1, f32 *, 4) = 90.0f;
    }
}