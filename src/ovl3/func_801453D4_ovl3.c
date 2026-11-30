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

M2C_UNK func_8012D2A0_ovl3(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
extern void *D_8015B1C4;

void func_801453D4_ovl3(void) {
    void *temp_s0;

    temp_s0 = D_8015B1C4;
    func_8012D2A0_ovl3(temp_s0 + 0x7F8, 1, 0x30, 0xC0);
    M2C_FIELD(temp_s0, f32 *, 0x838) = (f32) M2C_FIELD(temp_s0, s16 *, 0x86C);
    M2C_FIELD(temp_s0, f32 *, 0x83C) = (f32) M2C_FIELD(temp_s0, s16 *, 0x86E);
    if (!(M2C_FIELD(temp_s0, u16 *, 0x732) & 1)) {
        func_8012D2A0_ovl3(temp_s0 + 0x6E8, 1, 0x30, 0xC0);
        M2C_FIELD(temp_s0, f32 *, 0x728) = (f32) M2C_FIELD(temp_s0, s16 *, 0x75C);
        M2C_FIELD(temp_s0, f32 *, 0x72C) = (f32) M2C_FIELD(temp_s0, s16 *, 0x75E);
        M2C_FIELD(temp_s0, u16 *, 0x744) = (u16) M2C_FIELD(temp_s0, u16 *, 0x760);
    }
    if (!(M2C_FIELD(temp_s0, u16 *, 0x7BA) & 1)) {
        func_8012D2A0_ovl3(temp_s0 + 0x770, 1, 0x30, 0xC0);
        M2C_FIELD(temp_s0, f32 *, 0x7B0) = (f32) M2C_FIELD(temp_s0, s16 *, 0x7E4);
        M2C_FIELD(temp_s0, f32 *, 0x7B4) = (f32) M2C_FIELD(temp_s0, s16 *, 0x7E6);
        M2C_FIELD(temp_s0, u16 *, 0x7CC) = (u16) M2C_FIELD(temp_s0, u16 *, 0x7E8);
    }
}