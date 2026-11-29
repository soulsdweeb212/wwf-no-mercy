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

M2C_UNK func_800EB6D4(void *, M2C_UNK);             /* extern */
M2C_UNK func_8012CA7C(void *, s32, M2C_UNK, M2C_UNK); /* extern */
s32 func_8012E13C(s32, s32);                        /* extern */
s32 func_8012E294(s32, s32);                        /* extern */
M2C_UNK func_8012F848(void *, s32, M2C_UNK);        /* extern */
s32 func_80130364(void *, M2C_UNK, M2C_UNK);        /* extern */

void func_800EAC40(void *arg0) {
    M2C_UNK var_a1;
    s32 temp_v1;
    u16 temp_v0_4;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1_2;
    void *temp_v1_3;

    func_8012CA7C(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, s32 *, 0x30), 0, 0);
    temp_v0 = M2C_FIELD(arg0, void **, 0x2C);
    temp_v1 = M2C_FIELD(temp_v0, s32 *, 0x18);
    switch (temp_v1) {                              /* irregular */
    case 0:
        M2C_FIELD(temp_v0, u16 *, 0xB2) = 0U;
        temp_v0_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x298) = (s32) (func_8012E294(M2C_FIELD(temp_v0_2, s32 *, 0x298), M2C_FIELD(temp_v0_2, s32 *, 0x10C)) / 20);
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x18) + 1);
        /* fallthrough */
    case 1:
        temp_v0_3 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x10C) = func_8012E13C(M2C_FIELD(temp_v0_3, s32 *, 0x10C), M2C_FIELD(temp_v0_3, s32 *, 0x298));
        temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
        if ((M2C_FIELD(temp_a0, s16 *, 0xA6) == 0x310D) && (M2C_FIELD(temp_a0, s16 *, 0xA2) <= 0)) {
            func_8012F848(M2C_FIELD(arg0, void **, 0x2C), func_80130364(arg0, 1, 0), 2);
        }
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x2C);
        temp_v0_4 = M2C_FIELD(temp_v1_3, u16 *, 0xB2) + 1;
        M2C_FIELD(temp_v1_3, u16 *, 0xB2) = temp_v0_4;
        if ((s16) temp_v0_4 >= 0x15) {
            temp_a0_2 = M2C_FIELD(arg0, void **, 0x2C);
            var_a1 = 1;
            if (M2C_FIELD(temp_a0_2, s16 *, 0xA6) == 0x310C) {
                var_a1 = 0x32;
            }
            func_800EB6D4(temp_a0_2, var_a1);
        }
        return;
    }
}
