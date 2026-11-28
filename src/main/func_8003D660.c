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

M2C_UNK func_8003D530(M2C_UNK *, s32, M2C_UNK);     /* extern */
M2C_UNK func_8003D590(M2C_UNK *, s32, s32 *);       /* extern */
extern M2C_UNK D_800A8448;
extern s32 D_800A8454;

void func_8003D660(s8 *arg0) {
    s32 sp10;

    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xD2000000);
    func_8003D590(&D_800A8448, D_800A8454, &sp10);
    func_8003D530(&D_800A8448, D_800A8454 | 0x10000, 0xD2000000);
    func_8003D590(&D_800A8448, D_800A8454, &sp10);
    *arg0 = (s8) sp10;
}
