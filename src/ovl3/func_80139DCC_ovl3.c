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

M2C_UNK func_801391B0_ovl3(M2C_UNK);                /* extern */
M2C_UNK func_8013922C_ovl3(s8);                     /* extern */
M2C_UNK func_8013A0A4_ovl3(M2C_UNK);                /* extern */
extern M2C_UNK D_800AA050;
extern s16 D_801581C0;
extern s16 D_801595B2;
extern s32 D_8015B9E0;

void func_80139DCC_ovl3(void) {
    func_8013922C_ovl3(M2C_FIELD(&D_800AA050, s8 *, 0x38));
    func_801391B0_ovl3(0);
    func_8013A0A4_ovl3(0x643);
    D_801595B2 = 0;
    D_801581C0 = 0;
    D_8015B9E0 = 0x413;
}