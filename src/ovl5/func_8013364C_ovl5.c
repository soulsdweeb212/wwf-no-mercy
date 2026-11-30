#include "common.h"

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

M2C_UNK func_8010783C_ovl5(M2C_UNK);                /* extern */
s32 func_80138EF8_ovl5();                           /* extern */
M2C_UNK func_8013A690_ovl5(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_801409D4_ovl5(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_801507E0;

void func_8013364C_ovl5(void *arg0) {
    void *temp_v0;

    M2C_FIELD(arg0, s32 *, 0x4C4) = 0x80;
    if (func_80138EF8_ovl5() & 0xFF) {
        func_8010783C_ovl5(0);
        func_8013A690_ovl5(0, 0, 0x4995, 0x4994);
        func_801409D4_ovl5(0, 0, 0x10, 0xA, 0x64, 0);
        func_801409D4_ovl5(0, 0, 0, 0, 0, 0);
        func_801409D4_ovl5(0, 8, 0, 0, -0x64, 1);
        func_801409D4_ovl5(0, 0x37, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 4, 0, 0, -0x64, 0);
        func_801409D4_ovl5(0, 5, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 6, 0, 0x8000, -0x64, 0);
        func_801409D4_ovl5(0, 7, 0, 0x8000, -0x64, 0);
        temp_v0 = arg0 + 0x70;
        M2C_FIELD(arg0, void **, 0x18) = temp_v0;
        if (temp_v0 != NULL) {
            M2C_FIELD(arg0, s32 *, 0x74) = (s32) M2C_FIELD(arg0, s32 *, 0x1C);
        }
        D_801507E0 = 0;
    }
}