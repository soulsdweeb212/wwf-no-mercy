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

M2C_UNK func_80000D38(s32, s32, s32);               /* extern */
s32 func_8002B78C(M2C_UNK);                         /* extern */
M2C_UNK func_80036B60(s32, s32, M2C_UNK);           /* extern */
extern s32 D_8008D320;
extern s32 D_8008D324;

void func_8002B2DC(void) {
    s32 temp_v0;

    temp_v0 = func_8002B78C(0x58);
    D_8008D324 = temp_v0;
    func_80036B60(temp_v0 + 8, temp_v0 + 0x20, 4);
    func_80036B60(D_8008D324 + 0x30, D_8008D324 + 0x48, 4);
    func_80000D38(D_8008D320, D_8008D324, D_8008D324 + 8);
}
