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

s32 func_800ED5AC();                                /* extern */
M2C_UNK func_800EE1E4(void *);                      /* extern */
M2C_UNK func_8012CA7C(void *, void *, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_8012F660(void *, M2C_UNK);             /* extern */
M2C_UNK func_8014291C(void *, void *, M2C_UNK);     /* extern */
M2C_UNK func_80142AE4(void *, void *);              /* extern */

void func_800E9680(void *arg0) {
    void *temp_a0;
    void *temp_v1;

    if (func_800ED5AC() == 0) {
        func_8012CA7C(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, void **, 0x30), 0, 0);
        temp_a0 = M2C_FIELD(arg0, void **, 0x2C);
        if ((M2C_FIELD(temp_a0, s16 *, 0xA2) == 1) && (M2C_FIELD(M2C_FIELD(temp_a0, void **, 0x310), s32 *, 0x20) & 0x80000)) {
            temp_v1 = M2C_FIELD(arg0, void **, 0x30);
            M2C_FIELD(temp_v1, u16 *, 0x8C) = (u16) (M2C_FIELD(temp_v1, u16 *, 0x8C) | 0x400);
        }
        func_8014291C(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, void **, 0x30), 0);
        func_80142AE4(M2C_FIELD(arg0, void **, 0x2C), M2C_FIELD(arg0, void **, 0x30));
        func_800EE1E4(M2C_FIELD(arg0, void **, 0x2C));
        func_8012F660(arg0, 0x2480);
    }
}
