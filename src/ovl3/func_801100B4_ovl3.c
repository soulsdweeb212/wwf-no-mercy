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

s32 func_8010AD10_ovl3(s32);                        /* extern */
s32 func_8010ADC4_ovl3(s32);                        /* extern */
s32 func_8010ADF4_ovl3(s32);                        /* extern */
extern M2C_UNK D_8009ED0C;
extern M2C_UNK D_800A4038;
extern M2C_UNK D_800A5FB8;
extern M2C_UNK D_800A8958;
extern M2C_UNK D_800A945C;
extern M2C_UNK D_800A9478;

void func_801100B4_ovl3(s32 arg0) {
    s32 temp_s0;
    s32 temp_s1;

    if ((M2C_FIELD(&D_800A9478, s32 *, 0x104) & 0x80000) && (M2C_FIELD(&D_800A9478, s16 *, 0x112) == 2)) {
        if (arg0 != 0) {
            if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2) {
                M2C_FIELD(&D_800A4038, s32 *, 0) = (s32) M2C_FIELD(&D_800A4038, s32 *, 8);
                M2C_FIELD(&D_800A8958, s32 *, 0) = (s32) M2C_FIELD(&D_800A8958, s32 *, 8);
                M2C_FIELD(&D_800A4038, s32 *, 4) = (s32) M2C_FIELD(&D_800A4038, s32 *, 0xC);
                M2C_FIELD(&D_800A8958, s32 *, 4) = (s32) M2C_FIELD(&D_800A8958, s32 *, 0xC);
                M2C_FIELD(&D_800A5FB8, s32 *, 0x70) = (s32) M2C_FIELD(&D_800A5FB8, s32 *, 0x78);
            } else {
                M2C_FIELD(&D_800A4038, s32 *, 0) = (s32) M2C_FIELD(&D_800A4038, s32 *, 4);
                M2C_FIELD(&D_800A8958, s32 *, 0) = (s32) M2C_FIELD(&D_800A8958, s32 *, 4);
                M2C_FIELD(&D_800A5FB8, s32 *, 0x70) = (s32) M2C_FIELD(&D_800A5FB8, s32 *, 0x74);
            }
        }
    } else if (M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2) {
        temp_s0 = arg0 * 2;
        M2C_FIELD(&D_800A4038, s32 *, 0) = func_8010ADC4_ovl3(temp_s0);
        temp_s1 = temp_s0 + 1;
        M2C_FIELD(&D_800A8958, s32 *, 0) = func_8010ADF4_ovl3(temp_s0);
        M2C_FIELD(&D_800A4038, s32 *, 4) = func_8010ADC4_ovl3(temp_s1);
        M2C_FIELD(&D_800A8958, s32 *, 4) = func_8010ADF4_ovl3(temp_s1);
        M2C_FIELD(&D_800A5FB8, s32 *, 0x70) = func_8010AD10_ovl3(temp_s0);
    } else {
        M2C_FIELD(&D_800A4038, s32 *, 0) = func_8010ADC4_ovl3(arg0);
        M2C_FIELD(&D_800A8958, s32 *, 0) = func_8010ADF4_ovl3(arg0);
        M2C_FIELD(&D_800A5FB8, s32 *, 0x70) = func_8010AD10_ovl3(arg0);
        M2C_FIELD(&D_800A4038, s32 *, 4) = 0;
    }
    M2C_FIELD(&D_8009ED0C, s16 *, 4) = (s16) M2C_FIELD(&D_800A945C, u8 *, 0xC);
}