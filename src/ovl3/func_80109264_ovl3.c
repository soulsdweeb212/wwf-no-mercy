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

M2C_UNK func_80109238_ovl3(void *);                 /* extern */
M2C_UNK func_8010ABD8_ovl3(s32, M2C_UNK, M2C_UNK);  /* extern */
extern M2C_UNK D_800A9478;
extern M2C_UNK D_800BD930;
extern s32 D_8015B9E4;

void func_80109264_ovl3(void) {
    s32 var_s0;
    void *var_s1;

    var_s0 = 0;
    var_s1 = ((s8 *)&D_800A9478 + 0x12C);
    do {
        func_8010ABD8_ovl3(var_s0, -1, -1);
        func_80109238_ovl3(var_s1);
        var_s0 += 1;
        var_s1 += 0xC;
    } while (var_s0 < 0x32);
    M2C_FIELD(&D_800BD930, s32 *, 0x18) = 0;
    D_8015B9E4 = 0;
}