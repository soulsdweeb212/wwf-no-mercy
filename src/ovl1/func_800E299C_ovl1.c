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
M2C_UNK bzero(s32, M2C_UNK);                        /* extern */
M2C_UNK func_800082A8(u16, u8, s32, s32 *);         /* extern */
M2C_UNK func_800083BC(s32, void *, M2C_UNK);        /* extern */
extern u8 D_800F5E50;
extern u8 D_800F5E51;
extern u8 D_800F5E52;
extern u8 D_800F5E53;

void func_800E299C_ovl1(s32 arg0, void *arg1) {
    s32 sp10;
    s32 temp_s0;

    sp10 = 0;
    bcopy(arg1 + 0x31, arg0 + 0x2D, 0x17);
    func_800083BC(arg0, arg1, 0x14);
    func_800083BC(arg0 + 0x12, arg1 + 0x15, 0xA);
    func_800083BC(arg0 + 0x1B, arg1 + 0x20, 0x10);
    temp_s0 = arg0 + 0x29;
    bzero(temp_s0, 4);
    func_800082A8(M2C_FIELD(arg1, u16 *, 0x48), D_800F5E50, temp_s0, &sp10);
    func_800082A8((u16) M2C_FIELD(arg1, u8 *, 0x4A), D_800F5E51, temp_s0, &sp10);
    func_800082A8((u16) M2C_FIELD(arg1, u8 *, 0x4B), D_800F5E52, temp_s0, &sp10);
    func_800082A8((u16) M2C_FIELD(arg1, u8 *, 0x4C), D_800F5E53, temp_s0, &sp10);
}