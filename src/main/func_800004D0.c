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

M2C_UNK func_8000071C(M2C_UNK);                     /* extern */
M2C_UNK func_80000A90(M2C_UNK *, M2C_UNK *, M2C_UNK, M2C_UNK, s32); /* extern */
M2C_UNK func_80026830(s32);                         /* extern */
M2C_UNK func_80026BE0();                            /* extern */
M2C_UNK func_8002EA20(M2C_UNK, M2C_UNK *, M2C_UNK *, M2C_UNK); /* extern */
M2C_UNK func_80036110();                            /* extern */
M2C_UNK func_80037610(M2C_UNK, M2C_UNK);            /* extern */
extern s32 D_80000300;
extern M2C_UNK D_80057020;
extern M2C_UNK D_800570E0;
extern s32 D_8005711C;
extern M2C_UNK D_80057188;
extern M2C_UNK D_80059410;

void func_800004D0(s32 arg0) {
    M2C_UNK var_a3;

    func_8002EA20(0x96, &D_800570E0, &D_80057020, 0x30);
    func_80026BE0();
    D_8005711C = 0;
    func_8000071C(1);
    if (D_80000300 == 1) {
        var_a3 = 2;
    } else {
        var_a3 = 0x2C;
        if (D_80000300 == 2) {
            var_a3 = 0x1E;
        }
    }
    func_80000A90(&D_80057188, &D_80059410, 0x78, var_a3, 1);
    func_80026830(arg0);
    func_80037610(0, 0);
loop_5:
    func_80036110();
    goto loop_5;
}
