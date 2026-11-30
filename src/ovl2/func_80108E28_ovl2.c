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

M2C_UNK func_800E61FC_ovl1(M2C_UNK, M2C_UNK, M2C_UNK, M2C_UNK, s32, s32); /* extern */
M2C_UNK func_801089E8_ovl2(M2C_UNK);                /* extern */
M2C_UNK func_80108E0C_ovl2(M2C_UNK, s32, s32);      /* extern */
extern M2C_UNK D_800A9478;
extern s32 D_80106370;
extern s32 D_80106454;
extern s32 D_80106620;
extern s32 D_80106624;
extern s32 D_801066DC;
extern s32 D_80133B94;
extern M2C_UNK D_8015CD60;

void func_80108E28_ovl2(s32 arg0) {
    s32 var_s0;

    if ((M2C_FIELD(&D_800A9478, s32 *, 0x104) & 2) || (arg0 & 1)) {
        var_s0 = D_80133B94 + 1;
    } else {
        var_s0 = D_80133B94 + 2;
    }
    if (D_80106370 > 0) {
        func_80108E0C_ovl2(0, D_80133B94, arg0 | *(M2C_UNK *)((u8 *)&D_8015CD60 + (D_80133B94 * 4)));
        func_80108E0C_ovl2(1, var_s0, arg0 | *(M2C_UNK *)((u8 *)&D_8015CD60 + (var_s0 * 4)));
        if (!(D_80106454 & 0x100)) {
            func_801089E8_ovl2(0x10);
            if (D_80106624 < D_80106620) {
                D_801066DC = D_80106620;
            } else {
                D_801066DC = D_80106624;
            }
        } else {
            goto block_11;
        }
    } else {
        func_80108E0C_ovl2(0, D_80133B94, (arg0 & ~3) | *(M2C_UNK *)((u8 *)&D_8015CD60 + (D_80133B94 * 4)));
        if (D_80106370 != 0) {
            func_80108E0C_ovl2(1, var_s0, arg0);
        }
block_11:
        func_801089E8_ovl2(0);
        D_801066DC = D_80106620;
    }
    func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
}