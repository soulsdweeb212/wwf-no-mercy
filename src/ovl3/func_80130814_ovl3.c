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

s32 func_801091F0_ovl3();                           /* extern */
s32 func_8010AD2C_ovl3(s16);                        /* extern */
M2C_UNK func_8012EC60_ovl3(M2C_UNK);                /* extern */
extern M2C_UNK D_800A9478;
extern s16 D_80158F94;

void func_80130814_ovl3(void) {
    s32 temp_s0;

    if ((func_801091F0_ovl3() == 0xF) || (temp_s0 = func_8010AD2C_ovl3(M2C_FIELD(&D_800A9478, s16 *, 0x116)), ((temp_s0 + func_8010AD2C_ovl3(M2C_FIELD(&D_800A9478, s16 *, 0x118))) != 0))) {
        func_8012EC60_ovl3(0x87);
        D_80158F94 = 0x14;
        return;
    }
    func_8012EC60_ovl3(0x86);
}