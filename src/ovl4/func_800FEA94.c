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

M2C_UNK func_800FCEB4(M2C_UNK);                     /* extern */
s32 func_8012DFF4(void *);                          /* extern */
extern void *D_8015A6F0;

void func_800FEA94(void) {
    s32 temp_v0;
    s32 temp_v1;

    temp_v1 = M2C_FIELD(D_8015A6F0, s32 *, 4);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(D_8015A6F0, s16 *, 0xC) = 0x10;
        M2C_FIELD(D_8015A6F0, s32 *, 0x18) = (s32) (func_8012DFF4(D_8015A6F0) & 0xC);
        M2C_FIELD(D_8015A6F0, s32 *, 4) = (s32) (M2C_FIELD(D_8015A6F0, s32 *, 4) + 1);
        return;
    case 1:
        M2C_FIELD(D_8015A6F0, s16 *, 0xC) = 0x10;
        temp_v0 = M2C_FIELD(D_8015A6F0, s32 *, 0x18) - 1;
        M2C_FIELD(D_8015A6F0, s32 *, 0x18) = temp_v0;
        if (temp_v0 < 0) {
            func_800FCEB4(0);
        }
        return;
    }
}
