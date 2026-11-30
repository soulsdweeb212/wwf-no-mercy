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

M2C_UNK bzero(void *, M2C_UNK);                     /* extern */
M2C_UNK func_800E37D4_ovl1();                       /* extern */
M2C_UNK func_8013B57C_ovl3();                       /* extern */
M2C_UNK func_8013BABC_ovl3(M2C_UNK);                /* extern */
extern M2C_UNK D_800A3E48;
extern M2C_UNK D_800AA050;
extern s16 D_8015832C;
extern s16 D_801590CC;

void func_8013BA38_ovl3(void) {
    bzero((M2C_FIELD(&D_800AA050, s32 *, 0x34) * 0x34) + (((s8 *)&D_800A3E48 + 0x68)), 0x34);
    func_8013BABC_ovl3(0xD);
    func_8013B57C_ovl3();
    func_800E37D4_ovl1();
    D_801590CC = 8;
    if (D_8015832C > 0) {
        D_8015832C -= 1;
    }
}