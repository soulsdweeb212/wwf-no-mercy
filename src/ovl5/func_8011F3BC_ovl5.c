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

M2C_UNK func_8010783C_ovl5(M2C_UNK);                /* extern */
M2C_UNK func_80121CE4_ovl5(M2C_UNK);                /* extern */
s32 func_80138EF8_ovl5();                           /* extern */
extern s32 D_80150640;

void func_8011F3BC_ovl5(void *arg0) {
    M2C_FIELD(arg0, s32 *, 0x4C4) = 0x80;
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_80121CE4_ovl5(0);
        D_80150640 = 5;
    }
}