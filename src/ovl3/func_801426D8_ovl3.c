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

M2C_UNK func_80141D50_ovl3(u8, u16, void *);        /* extern */

void func_801426D8_ovl3(void *arg0) {
    func_80141D50_ovl3(M2C_FIELD(arg0, u8 *, 0x61), M2C_FIELD(arg0, u16 *, 0x62), arg0 + 0x74);
}