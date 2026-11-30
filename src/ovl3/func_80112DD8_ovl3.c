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

u8 *func_80008184(s32, M2C_UNK, s32);               /* extern */
M2C_UNK func_80112C6C_ovl3(u8 *, void *, s32);      /* extern */
extern u8 D_801488B8;

u8 *func_80112DD8_ovl3(void *arg0, s32 arg1) {
    s32 temp_a2;
    u8 *temp_v0;

    temp_a2 = M2C_FIELD(arg0, s16 *, 0) + (M2C_FIELD(arg0, s16 *, 2) * 0x64) + (M2C_FIELD(arg0, s16 *, 4) * 0x2710);
    temp_v0 = func_80008184(temp_a2 + ((arg1 + 1) * 0xF4240), 0xE, temp_a2);
    if (temp_v0 == NULL) {
        return &D_801488B8;
    }
    if (*temp_v0 == 0xFF) {
        func_80112C6C_ovl3(temp_v0, arg0, arg1);
    }
    return temp_v0;
}