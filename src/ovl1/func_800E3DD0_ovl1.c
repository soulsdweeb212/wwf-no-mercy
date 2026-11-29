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

M2C_UNK func_800E2838_ovl1(void *, void *);         /* extern */
M2C_UNK func_800E39EC_ovl1(void *);                 /* extern */
M2C_UNK func_800E3BC4_ovl1(void *);                 /* extern */
extern M2C_UNK D_80091C84;
extern M2C_UNK D_80097EC0;
extern M2C_UNK D_800A9478;
extern M2C_UNK D_800A9FD4;
extern void *D_800F6134;

void func_800E3DD0_ovl1(void) {
    u8 temp_a0;
    void *temp_s0;

    M2C_FIELD(&D_800A9478, s32 *, 0x104) = (s32) M2C_FIELD(D_800F6134, u8 *, 0x6F90);
    M2C_FIELD(&D_80091C84, s32 *, 4) = (s32) M2C_FIELD(D_800F6134, u8 *, 0x6F92);
    M2C_FIELD(&D_800A9478, s16 *, 0x112) = (s16) (M2C_FIELD(D_800F6134, u8 *, 0x6F93) + 1);
    temp_a0 = M2C_FIELD(D_800F6134, u8 *, 0x6F91);
    temp_s0 = D_800F6134 + 0x6F90;
    if (temp_a0 >= 8U) {
        M2C_FIELD(&D_80097EC0, s32 *, 8) = -1;
    } else {
        M2C_FIELD(&D_80097EC0, s32 *, 8) = (s32) temp_a0;
    }
    func_800E39EC_ovl1(temp_s0 + 8);
    func_800E3BC4_ovl1(temp_s0 + 0x38);
    func_800E2838_ovl1(temp_s0 + 4, ((s8 *)&D_800A9FD4 + 0x70));
}