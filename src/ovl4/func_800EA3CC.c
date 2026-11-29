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

M2C_UNK func_8012C928(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8012F660(void *, M2C_UNK, void *);     /* extern */
M2C_UNK func_8012F848(void *, M2C_UNK, M2C_UNK);    /* extern */

void func_800EA3CC(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_v1;
    void *temp_a2;
    void *temp_v1_2;

    func_8012C928(M2C_FIELD(arg0, void **, 0x2C), 0x40000000, 0, 2);
    temp_a2 = M2C_FIELD(arg0, void **, 0x2C);
    temp_v1 = M2C_FIELD(temp_a2, s32 *, 0x18);
    switch (temp_v1) {                              /* irregular */
    case 0:
        var_a1 = 0x2E66;
        if (M2C_FIELD(M2C_FIELD(temp_a2, void **, 0x2E4), s32 *, 0x34) & 1) {
            var_a1 = 0x2E65;
        }
        func_8012F848(temp_a2, var_a1, 3);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), u16 *, 0xB2) = 0U;
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x18) + 1);
        return;
    case 1:
        M2C_FIELD(temp_a2, u16 *, 0xB2) = (u16) (M2C_FIELD(temp_a2, u16 *, 0xB2) + 1);
        func_8012F660(arg0, 0, temp_a2);
        return;
    }
}
