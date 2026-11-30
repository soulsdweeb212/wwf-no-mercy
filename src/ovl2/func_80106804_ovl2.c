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

M2C_UNK func_8002585C();                            /* extern */
M2C_UNK func_800E18E4_ovl1(M2C_UNK *);              /* extern */
M2C_UNK func_800E2E88_ovl1();                       /* extern */
M2C_UNK func_801067B4_ovl2();                       /* extern */
s32 func_8010CD18_ovl2();                           /* extern */
M2C_UNK func_801178A0_ovl2();                       /* extern */
M2C_UNK func_8011D640_ovl2();                       /* extern */
extern s32 D_800457A0;
extern s32 D_80097EC0;
extern M2C_UNK D_8009ED0C;
extern s32 D_800A10B0;
extern M2C_UNK D_800A84F0;
extern s32 D_801056D0;
extern M2C_UNK D_80124148;
extern s32 D_8015CD04;
extern s32 D_8015CD80;

void func_80106804_ovl2(void) {
    func_800E18E4_ovl1(&D_80124148);
    D_800457A0 = 0;
    D_801056D0 = 0xFF;
    D_8015CD04 = 0;
    func_801067B4_ovl2();
    if (D_800A10B0 != 0x18) {
        func_800E2E88_ovl1();
    }
    if (D_800A10B0 & 0x30) {
        M2C_FIELD(&D_8009ED0C, s32 *, 0x10) = 2;
        if ((D_800A10B0 == 0x18) && !(D_80097EC0 & 0x08000000)) {
            M2C_FIELD(&D_800A84F0, s32 *, 0x23C) = func_8010CD18_ovl2();
        }
    } else {
        D_80097EC0 = 0;
        func_801178A0_ovl2();
        D_8015CD80 = 0x20;
    }
    func_8011D640_ovl2();
    func_8002585C();
}