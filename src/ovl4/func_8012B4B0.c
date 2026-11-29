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

M2C_UNK func_800EC880(void *, s32);                 /* extern */
s32 func_8012069C(void *, M2C_UNK, M2C_UNK);        /* extern */
M2C_UNK func_80121330(void *, s32, M2C_UNK);        /* extern */
s32 func_8012A400(void *);                          /* extern */
s32 func_8012E0DC(s32);                             /* extern */
s32 func_8012E294(s32, s32);                        /* extern */
M2C_UNK func_8012F660(void *, M2C_UNK);             /* extern */
M2C_UNK func_8012F848(void *, s32, M2C_UNK);        /* extern */

void func_8012B4B0(void *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v1;
    u32 var_s0;
    void *temp_a1;
    void *temp_v1_2;
    void *temp_v1_3;

    if (func_8012A400(M2C_FIELD(arg0, void **, 0x2C)) == 0) {
        temp_a1 = M2C_FIELD(arg0, void **, 0x2C);
        temp_v1 = M2C_FIELD(temp_a1, s32 *, 0x18);
        switch (temp_v1) {                          /* irregular */
        case 0:
            temp_v0 = func_8012E294(M2C_FIELD(temp_a1, s32 *, 0x10C), M2C_FIELD(temp_a1, s32 *, 0x24));
            if (func_8012E0DC(temp_v0) >= 0x756) {
                var_s0 = 2;
            } else if (func_8012E0DC(temp_v0) < 0xAA) {
                var_s0 = 2;
            } else {
                var_s0 = (u32) ~temp_v0 >> 0x1F;
            }
            func_800EC880(M2C_FIELD(arg0, void **, 0x2C), var_s0 | 0x54);
            func_8012F848(M2C_FIELD(arg0, void **, 0x2C), var_s0 + 0x32AF, 6);
            temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(temp_v1_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x18) + 1);
            return;
        case 1:
            temp_v0_2 = func_8012069C(temp_a1, 0, 0x19);
            if (temp_v0_2 != -1) {
                temp_v1_3 = M2C_FIELD(arg0, void **, 0x2C);
                M2C_FIELD(temp_v1_3, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_3, s32 *, 0x18) + 1);
                func_80121330(M2C_FIELD(arg0, void **, 0x2C), temp_v0_2, 1);
            }
            /* fallthrough */
        case 2:
            func_8012F660(arg0, 0);
            break;
        }
    }
}
