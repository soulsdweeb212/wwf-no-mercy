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
M2C_UNK func_8012CA7C(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8012F848(void *, s32, M2C_UNK);        /* extern */
M2C_UNK func_8012FFF0(void *);                      /* extern */
M2C_UNK func_8013026C(void *);                      /* extern */

void func_80111DA8(void *arg0) {
    s32 temp_v1;
    void *temp_a0;
    void *temp_a0_2;
    void *temp_v0;
    void *temp_v1_2;
    void *temp_v1_3;
    void *temp_v1_4;

    temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
    temp_v1 = M2C_FIELD(temp_a0, s32 *, 0x18);
    switch (temp_v1) {                              /* irregular */
    case 0:
        func_8013026C(temp_a0);
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x18) + 1);
        /* fallthrough */
    case 1:
        temp_v0 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v0, u16 *, 0x80) = (u16) (M2C_FIELD(temp_v0, u16 *, 0x80) | 9);
        temp_v1_3 = M2C_FIELD(arg0, void **, 0x30);
        if (M2C_FIELD(temp_v1_3, u16 *, 0x9C) & 1) {
            func_8012F848(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(temp_v1_3, s16 *, 0xA6) + 1, 6);
            temp_v1_4 = M2C_FIELD(arg0, void **, 0x2C);
            M2C_FIELD(temp_v1_4, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_4, s32 *, 0x18) + 1);
            return;
        }
        return;
    case 2:
        M2C_FIELD(temp_a0, u16 *, 0x80) = (u16) (M2C_FIELD(temp_a0, u16 *, 0x80) | 1);
        func_8012CA7C(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, void **, 0x30), 0, 0);
        temp_a0_2 = M2C_FIELD(arg0, void **, 0x2C);
        if (M2C_FIELD(temp_a0_2, s16 *, 0xA2) < 3) {
            func_8012FFF0(temp_a0_2);
            func_800EB6D4(M2C_FIELD(arg0, void **, 0x2C), 0x31);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x18) = 1;
        }
        break;
    }
}
