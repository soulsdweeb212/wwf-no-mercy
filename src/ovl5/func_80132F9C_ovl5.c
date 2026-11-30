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

M2C_UNK func_8001A4A4(M2C_UNK, M2C_UNK, s32, M2C_UNK); /* extern */
M2C_UNK func_80135E4C_ovl5(void *, M2C_UNK, M2C_UNK, M2C_UNK); /* extern */
M2C_UNK func_80138FE8_ovl5(M2C_UNK);                /* extern */
M2C_UNK func_801409D4_ovl5(M2C_UNK, s32, M2C_UNK, M2C_UNK, s32, s32); /* extern */
extern s32 D_801507E0;
extern s32 D_801507E4;

void func_80132F9C_ovl5(void *arg0) {
    s32 var_s0;

    func_801409D4_ovl5(0, 0, 0x12, 5, 0, 0);
    func_801409D4_ovl5(0, 8, 0, 0x80, 0, 1);
    func_801409D4_ovl5(0, 0x37, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0x38, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 0xA, 0, 0x80, 0x64, 0);
    func_801409D4_ovl5(0, 4, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 6, 0, 0x80, 0, 0);
    func_801409D4_ovl5(0, 7, 0, 0x80, 0, 0);
    if (M2C_FIELD(arg0, s32 *, 0) == 7) {
        func_801409D4_ovl5(1, 0, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 1, 0xF, 5, 0, 0);
        func_801409D4_ovl5(1, 2, 0xF, 5, 0, 0);
        var_s0 = 0;
        do {
            func_801409D4_ovl5(1, var_s0 + 3, 0xF, 5, 0, 0);
            var_s0 += 1;
        } while (var_s0 < 0x24);
        func_801409D4_ovl5(1, 0x27, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2C, 0xF, 5, 0, 3);
        func_801409D4_ovl5(1, 0x2F, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x31, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x30, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x32, 0x12, 5, 0, 0);
        func_801409D4_ovl5(1, 0x36, 0x12, 5, 0, 0);
    } else {
        func_80135E4C_ovl5(arg0, 0, 0xFF, 0);
        func_8001A4A4(-1, 0, M2C_FIELD(arg0, s32 *, 0x4BC) + 0x5C7, 3);
        D_801507E4 = 0;
        func_80138FE8_ovl5(1);
    }
    M2C_FIELD(arg0, s32 *, 0x4C4) = 0x80;
    M2C_FIELD(arg0, s32 *, 0x4C8) = 0x80;
    D_801507E0 = 4;
}