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

extern M2C_UNK D_800A875C;
extern M2C_UNK D_800A945C;
extern M2C_UNK D_800A946E;
extern void *D_800F6134;

void func_800E2E88_ovl1(void) {
    s32 var_a1;
    s32 var_a2;
    s32 var_a3;
    u32 temp_a0;
    u32 temp_v1;
    void *temp_v0;

    var_a3 = 0;
    var_a1 = 0;
    var_a2 = 0x6B5B;
    temp_v1 = M2C_FIELD(D_800F6134, u8 *, 0x6B58) | (M2C_FIELD(D_800F6134, u8 *, 0x6B59) << 8) | (M2C_FIELD(D_800F6134, u8 *, 0x6B5A) << 0x10);
    M2C_FIELD(&D_800A945C, s8 *, 0xC) = (s8) (temp_v1 & 7);
    M2C_FIELD(&D_800A945C, s8 *, 0xD) = (s8) ((temp_v1 >> 3) & 1);
    M2C_FIELD(&D_800A945C, s8 *, 0xE) = (s8) ((temp_v1 >> 4) & 1);
    M2C_FIELD(&D_800A945C, s8 *, 0xF) = (s8) ((temp_v1 >> 5) & 1);
    M2C_FIELD(&D_800A945C, s8 *, 0x10) = (s8) ((temp_v1 >> 6) & 1);
    M2C_FIELD(&D_800A945C, s8 *, 0x11) = (s8) ((temp_v1 >> 7) & 7);
    M2C_FIELD(&D_800A946E, s8 *, 0) = (s8) ((temp_v1 >> 0xA) & 3);
    M2C_FIELD(&D_800A946E, s8 *, 1) = (s8) ((temp_v1 >> 0xC) & 0xF);
    M2C_FIELD(&D_800A946E, s8 *, 2) = (s8) ((temp_v1 >> 0x10) & 3);
    do {
        var_a3 += 1;
        temp_v0 = D_800F6134 + var_a2;
        var_a2 += 3;
        temp_a0 = M2C_FIELD(temp_v0, u8 *, 0) | (M2C_FIELD(temp_v0, u8 *, 1) << 8) | (M2C_FIELD(temp_v0, u8 *, 2) << 0x10);
        *(((s8 *)&D_800A875C + 4) + var_a1) = temp_a0 & 7;
        *(((s8 *)&D_800A875C + 5) + var_a1) = (temp_a0 >> 3) & 7;
        *(((s8 *)&D_800A875C + 6) + var_a1) = (temp_a0 >> 6) & 7;
        *(((s8 *)&D_800A875C + 7) + var_a1) = (temp_a0 >> 9) & 7;
        *(((s8 *)&D_800A875C + 8) + var_a1) = (temp_a0 >> 0xC) & 7;
        *(((s8 *)&D_800A875C + 9) + var_a1) = (temp_a0 >> 0xF) & 7;
        *(((s8 *)&D_800A875C + 0xA) + var_a1) = (temp_a0 >> 0x12) & 7;
        *(((s8 *)&D_800A875C + 0xB) + var_a1) = (s8) (temp_a0 >> 0x15);
        var_a1 += 9;
    } while (var_a3 < 4);
}