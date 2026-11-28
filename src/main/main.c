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

M2C_UNK func_80030730(M2C_UNK);                     /* extern */
M2C_UNK func_80037520(M2C_UNK *, M2C_UNK, M2C_UNK *, s32, M2C_UNK *, s32); /* extern */
M2C_UNK func_800376E0(M2C_UNK *);                   /* extern */
M2C_UNK __osInitialize_common();                            /* extern */
extern M2C_UNK D_80056670;
extern M2C_UNK D_80057020;
extern M2C_UNK func_800004D0;

void main(s32 arg0) {
    __osInitialize_common();
    func_80030730(0x7080);
    func_80037520(&D_80056670, 1, &func_800004D0, arg0, &D_80057020, 8);
    func_800376E0(&D_80056670);
}
