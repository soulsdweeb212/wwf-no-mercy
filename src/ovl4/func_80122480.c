#include "common.h"

/* machine draft (m2c) for gcc-2.7.2-kmc -G0 -mips3 -mgp32 -mfp32 -O2, tried by autopilot */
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

M2C_UNK func_800173C0(M2C_UNK);                     /* extern */
extern s32 D_80097EC0;
extern s32 D_800A9950;

void func_80122480(void *arg0, void *arg1) {
    s16 temp_v1;

    if ((D_800A9950 & 0x2000) && (M2C_FIELD(arg0, u16 *, 0x82) & 1) && (temp_v1 = M2C_FIELD(arg1, s16 *, 0x9E), (M2C_FIELD(arg0, s32 *, 0xC) != temp_v1)) && (M2C_FIELD(arg0, s16 *, 0x9E) != temp_v1) && (M2C_FIELD(arg0, u8 *, 0xE9) & M2C_FIELD(arg1, u8 *, 0xE9) & 0x10)) {
        if (D_80097EC0 & 0x80000) {
            M2C_FIELD(arg0, u16 *, 0x8C) = (u16) (M2C_FIELD(arg0, u16 *, 0x8C) | 0x1000);
            M2C_FIELD(arg1, u16 *, 0x8C) = (u16) (M2C_FIELD(arg1, u16 *, 0x8C) | 0x2000);
            M2C_FIELD(arg0, s32 *, 0x6C) = (s32) M2C_FIELD(arg1, s16 *, 0x9E);
            return;
        }
        M2C_FIELD(arg0, u16 *, 0x94) = (u16) (M2C_FIELD(arg0, u16 *, 0x94) | 0x400);
        M2C_FIELD(arg0, s32 *, 0x6C) = (s32) M2C_FIELD(arg1, s16 *, 0x9E);
        func_800173C0(1);
    }
}
