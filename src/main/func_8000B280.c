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

M2C_UNK *func_800007D4(M2C_UNK);                    /* extern */
M2C_UNK func_8000B004();                            /* extern */
M2C_UNK func_8000B1FC();                            /* extern */
M2C_UNK func_8000B250();                            /* extern */
M2C_UNK bzero(M2C_UNK *, M2C_UNK);          /* extern */
extern M2C_UNK *D_80047E90;
extern M2C_UNK *D_80047E94;
extern M2C_UNK D_80069670;
extern M2C_UNK D_800696C0;

void func_8000B280(void) {
    M2C_UNK *temp_v0;
    M2C_UNK *temp_v0_2;

    bzero(&D_80069670, 0x4E);
    bzero(&D_800696C0, 0xD8);
    if (D_80047E90 == NULL) {
        temp_v0 = func_800007D4(0x46E0);
        D_80047E94 = temp_v0;
        bzero(temp_v0, 0xD8);
        temp_v0_2 = func_800007D4(0x6660);
        D_80047E90 = temp_v0_2;
        bzero(temp_v0_2, 0x4E);
    }
    func_8000B1FC();
    func_8000B004();
    func_8000B250();
}
