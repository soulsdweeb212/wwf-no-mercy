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

f32 func_80036460(f32);                             /* extern */
extern f64 D_8014DED0;

void func_8014241C_ovl5(void *arg0) {
    f32 temp_fv0;

    temp_fv0 = (f32) ((f64) M2C_FIELD(arg0, f32 *, 0x114) + D_8014DED0);
    M2C_FIELD(arg0, f32 *, 0x114) = temp_fv0;
    if (temp_fv0 >= 6.2831855f) {
        M2C_FIELD(arg0, f32 *, 0x114) = (f32) (temp_fv0 - 6.2831855f);
    }
    M2C_FIELD(arg0, f32 *, 0xF8) = (f32) ((func_80036460(M2C_FIELD(arg0, f32 *, 0x114)) * 0.1f) + 1.0f);
    M2C_FIELD(arg0, f32 *, 0xFC) = (f32) ((func_80036460(M2C_FIELD(arg0, f32 *, 0x114)) * 0.1f) + 1.0f);
}