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

s32 func_8012A400(void *);                          /* extern */
s32 func_8012F660(void *, M2C_UNK);                 /* extern */
M2C_UNK func_8012F848(void *, M2C_UNK, M2C_UNK);    /* extern */

void func_8012ADCC(void *arg0) {
    void *temp_v1;
    void *temp_v1_2;

    if (func_8012A400(M2C_FIELD(arg0, void **, 0x2C)) == 0) {
        func_8012F848(M2C_FIELD(arg0, void **, 0x2C), 0x32BC, 6);
        if (func_8012F660(arg0, 0) != 0) {
            temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(temp_v1, s32 *, 0x48) = (s32) (M2C_FIELD(temp_v1, s32 *, 0x48) - 1);
            temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(temp_v1_2, u16 *, 0x82) = (u16) (M2C_FIELD(temp_v1_2, u16 *, 0x82) & 0xFFEF);
        }
    }
}
