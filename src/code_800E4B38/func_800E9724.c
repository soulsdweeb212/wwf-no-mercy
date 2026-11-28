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

M2C_UNK func_800ED6E8(void *);                      /* extern */
M2C_UNK func_800EE1E4(void *);                      /* extern */
M2C_UNK func_801227A4(s32, s32, void *, M2C_UNK);   /* extern */
M2C_UNK func_8012CA7C(void *, s32, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8012FFF0(void *);                      /* extern */

void func_800E9724(void *arg0) {
    s32 temp_a0_2;
    void *temp_a0;
    void *temp_a2;
    void *temp_v1;

    func_8012CA7C(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, s32 *, 0x30), 0, 0);
    temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
    if (M2C_FIELD(temp_a0, s16 *, 0xA2) == 1) {
        func_8012FFF0(temp_a0);
        func_800ED6E8(M2C_FIELD(arg0, void **, 0x2C));
        temp_a2 = M2C_FIELD(arg0, void **, 0x2C);
        if (!(M2C_FIELD(temp_a2, u16 *, 0x8C) & 0x400)) {
            temp_a0_2 = M2C_FIELD(arg0, s32 *, 0x30);
            func_801227A4(temp_a0_2, temp_a0_2, temp_a2, 2);
        }
        temp_v1 = M2C_FIELD(arg0, void **, 0x2C);
        M2C_FIELD(temp_v1, u16 *, 0x8C) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x8C) & 0xFBFF);
    }
    func_800EE1E4(M2C_FIELD(arg0, void **, 0x2C));
}
