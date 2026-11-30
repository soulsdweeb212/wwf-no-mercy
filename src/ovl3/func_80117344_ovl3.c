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

M2C_UNK func_800E06D8_ovl1(void **, M2C_UNK);       /* extern */
extern M2C_UNK D_F3748;
extern M2C_UNK D_F3780;
extern M2C_UNK D_F37B0;

void func_80117344_ovl3(void **arg0, s32 arg1, s32 arg2) {
    void *sp10;
    u32 temp_a0;
    u32 temp_a0_2;
    u32 temp_s0;
    u32 temp_s1;
    void *temp_a0_3;
    void *temp_v1;
    void *temp_v1_2;

    temp_v1 = *arg0;
    sp10 = temp_v1 + 8;
    M2C_FIELD(temp_v1, M2C_UNK **, 4) = &D_F3780;
    M2C_FIELD(temp_v1, s32 *, 0) = 0xDE000000;
    sp10 = temp_v1 + 0x10;
    M2C_FIELD(temp_v1, s32 *, 8) = 0xDE000000;
    M2C_FIELD(temp_v1, M2C_UNK **, 0xC) = &D_F3748;
    func_800E06D8_ovl1(&sp10, 0x65);
    temp_v1_2 = sp10;
    temp_a0 = (u32) ((arg2 + 0x10) << 0x12) >> 0x10;
    temp_s0 = (u32) (arg2 << 0x12) >> 0x10;
    sp10 = temp_v1_2 + 8;
    M2C_FIELD(temp_v1_2, s32 *, 0) = 0x02180000;
    M2C_FIELD(temp_v1_2, s32 *, 4) = (s32) (temp_a0 | 0x01E40000);
    sp10 = temp_v1_2 + 0x10;
    M2C_FIELD(temp_v1_2, s32 *, 0xC) = (s32) (temp_s0 | 0x01E40000);
    M2C_FIELD(temp_v1_2, s32 *, 8) = 0x02180002;
    sp10 = temp_v1_2 + 0x18;
    M2C_FIELD(temp_v1_2, s32 *, 0x10) = 0x02180004;
    M2C_FIELD(temp_v1_2, s32 *, 0x14) = (s32) (temp_a0 | 0x02440000);
    sp10 = temp_v1_2 + 0x20;
    M2C_FIELD(temp_v1_2, s32 *, 0x18) = 0x02180006;
    M2C_FIELD(temp_v1_2, s32 *, 0x1C) = (s32) (temp_s0 | 0x02440000);
    sp10 = temp_v1_2 + 0x28;
    temp_a0_2 = (u32) (arg1 << 0x19) >> 0x10;
    M2C_FIELD(temp_v1_2, s32 *, 0x20) = 0x02140000;
    M2C_FIELD(temp_v1_2, u32 *, 0x24) = temp_a0_2;
    sp10 = temp_v1_2 + 0x30;
    temp_s1 = (u32) (((arg1 * 0x10) + 0xF) << 0x15) >> 0x10;
    M2C_FIELD(temp_v1_2, s32 *, 0x28) = 0x02140002;
    M2C_FIELD(temp_v1_2, s32 *, 0x2C) = (s32) (temp_a0_2 | 0x01E00000);
    sp10 = temp_v1_2 + 0x38;
    M2C_FIELD(temp_v1_2, u32 *, 0x34) = temp_s1;
    M2C_FIELD(temp_v1_2, s32 *, 0x30) = 0x02140004;
    sp10 = temp_v1_2 + 0x40;
    M2C_FIELD(temp_v1_2, s32 *, 0x38) = 0x02140006;
    M2C_FIELD(temp_v1_2, s32 *, 0x3C) = (s32) (temp_s1 | 0x01E00000);
    sp10 = temp_v1_2 + 0x48;
    temp_a0_3 = temp_v1_2 + 0x50;
    M2C_FIELD(temp_v1_2, s32 *, 0x44) = 0x604;
    M2C_FIELD(temp_v1_2, s32 *, 0x40) = 0x07000206;
    sp10 = temp_a0_3;
    M2C_FIELD(temp_v1_2, s32 *, 0x48) = 0xDE000000;
    M2C_FIELD(temp_v1_2, M2C_UNK **, 0x4C) = &D_F37B0;
    *arg0 = temp_a0_3;
}