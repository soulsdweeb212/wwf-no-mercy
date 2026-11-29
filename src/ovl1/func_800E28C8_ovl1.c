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

M2C_UNK bcopy(s32, s32, M2C_UNK);                   /* extern */
s16 func_80008350(u8, s32, s32 *);                  /* extern */
M2C_UNK func_80008468(void *, s32, M2C_UNK);        /* extern */
extern u8 D_800F5E50;
extern u8 D_800F5E51;
extern u8 D_800F5E52;
extern u8 D_800F5E53;

void func_800E28C8_ovl1(s32 arg0, void *arg1) {
    s32 sp10;
    s32 temp_s0;

    sp10 = 0;
    bcopy(arg0 + 0x2D, arg1 + 0x31, 0x17);
    func_80008468(arg1, arg0, 0x14);
    func_80008468(arg1 + 0x15, arg0 + 0x12, 0xA);
    func_80008468(arg1 + 0x20, arg0 + 0x1B, 0x10);
    temp_s0 = arg0 + 0x29;
    M2C_FIELD(arg1, s16 *, 0x48) = func_80008350(D_800F5E50, temp_s0, &sp10);
    M2C_FIELD(arg1, s8 *, 0x4A) = func_80008350(D_800F5E51, temp_s0, &sp10);
    M2C_FIELD(arg1, s8 *, 0x4B) = func_80008350(D_800F5E52, temp_s0, &sp10);
    M2C_FIELD(arg1, s8 *, 0x4C) = func_80008350(D_800F5E53, temp_s0, &sp10);
}