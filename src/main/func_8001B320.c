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

M2C_UNK func_8001BDDC();                            /* extern */
s32 func_8001EB04();                                /* extern */
M2C_UNK func_8001FFA8();                            /* extern */
M2C_UNK func_80022CEC();                            /* extern */
extern u8 D_80097FD8;
extern s16 D_800A8968;

void func_8001B320(void) {
    if (((D_800A8968 >= 0xA) & (D_800A8968 != 0x1E)) && ((D_80097FD8 != 3) || ((func_8001EB04() << 0x10) == 0))) {
        func_8001FFA8();
        return;
    }
    func_80022CEC();
    func_8001BDDC();
}
