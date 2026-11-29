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
M2C_UNK func_800EB77C(void *, M2C_UNK, void *, M2C_UNK); /* extern */
s16 func_8011241C(void *, M2C_UNK, M2C_UNK);        /* extern */
s32 func_8012F660(void *, M2C_UNK);                 /* extern */
M2C_UNK func_8012F848(void *, s32, M2C_UNK);        /* extern */
M2C_UNK func_8012FFF0(void *);                      /* extern */

void func_8010E7F4(void *arg0) {
    s32 temp_v1;
    void *temp_a0;
    void *temp_v1_2;

    temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
    temp_v1 = M2C_FIELD(temp_a0, s32 *, 0x18);
    switch (temp_v1) {                              /* irregular */
    case 0:
        if (M2C_FIELD(temp_a0, u8 *, 0xF0) & 6) {
            func_8012F848(temp_a0, 0x2F32, 3);
            func_800EB77C(M2C_FIELD(arg0, void **, 0x2C), 0x3E, M2C_FIELD(arg0, void **, 0x30), 0x3F);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x18) = 1;
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x18) = 2;
            return;
        }
        func_8012F848(temp_a0, M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s16 *, 0xA6) + 1, 3);
        M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s32 *, 0x78) = (s32) M2C_FIELD(M2C_FIELD(arg0, void **, 0x30), s32 *, 0x78);
        temp_v1_2 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1_2, s32 *, 0x18) = (s32) (M2C_FIELD(temp_v1_2, s32 *, 0x18) + 1);
        return;
    case 1:
        if (M2C_FIELD(temp_a0, s16 *, 0xA2) == temp_v1) {
            func_8012FFF0(temp_a0);
            func_800EB6D4(M2C_FIELD(arg0, void **, 0x2C), 0x34);
            return;
        }
        return;
    case 2:
        if (func_8012F660(arg0, 0x25D) != 0) {
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s16 *, 0xB4) = func_8011241C(M2C_FIELD(arg0, void **, 0x2C), 0, 2);
            M2C_FIELD(M2C_FIELD(arg0, void **, 0x2C), s8 *, 0xE4) = 0;
        }
        break;
    }
}
