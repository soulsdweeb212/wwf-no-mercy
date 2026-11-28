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

M2C_UNK func_8002E160(s32, s32);                    /* extern */
M2C_UNK func_8002E1F0(s32);                         /* extern */
extern s32 D_8008D288;

void func_8002880C(void *arg0, s32 arg1) {
    if (M2C_FIELD(arg0, u8 *, 0xC9) != 0) {
        func_8002E1F0(D_8008D288 + (arg1 * 0x1C));
    }
    M2C_FIELD(arg0, u8 *, 0xC9) = 1U;
    func_8002E160(D_8008D288 + (arg1 * 0x1C), M2C_FIELD(arg0, s32 *, 8));
    M2C_FIELD(arg0, s32 *, 8) = 0;
}
