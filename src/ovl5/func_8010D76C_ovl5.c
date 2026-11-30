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

M2C_UNK func_801409D4_ovl5(M2C_UNK, s32, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_80150310;

void func_8010D76C_ovl5(void *arg0) {
    func_801409D4_ovl5(1, D_80150310, 0xF, 5, 0, 3);
    *M2C_FIELD(arg0, s32 **, 0x4C0) = -1;
}