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

extern M2C_UNK D_800A93C8;
extern s32 D_800F295C;
extern s32 D_801056D0;
extern s16 D_801066D8;
extern u16 D_801066E0;
extern u16 D_80133C44;
extern u16 D_80133C80;

void func_8010DDCC_ovl2(void) {
    if ((D_80133C44 & 0xF0) == 0x40) {
        if ((u32) (M2C_FIELD(&D_800A93C8, s32 *, 0x50) + 8) < 9U) {
            goto block_7;
        }
        goto block_4;
    }
    if (D_801066D8 >= 0x808) {
block_4:
        D_801066E0 = 0;
        return;
    }
    if ((D_800F295C == 0) && (D_801056D0 == 0)) {
block_7:
        D_801066E0 = D_80133C80;
    }
}