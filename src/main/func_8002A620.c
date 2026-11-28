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

M2C_UNK func_8002A688(M2C_UNK);                     /* extern */
M2C_UNK func_8002AD70(M2C_UNK);                     /* extern */
extern s32 D_80053410;
extern s32 D_80053414;
extern s32 D_800A9958;

void func_8002A620(s32 arg0, M2C_UNK arg1) {
    if (D_80053410 == 0) {
        D_80053410 = arg0;
        if (D_80053414 == 0) {
            func_8002AD70(arg1);
            D_800A9958 = D_80053410;
            D_80053414 = D_80053410;
            func_8002A688(arg1);
        }
    }
}
