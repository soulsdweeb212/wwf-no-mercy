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

M2C_UNK func_800DDEA4_ovl1(void **, M2C_UNK, M2C_UNK, M2C_UNK, s32); /* extern */
s32 func_80110820_ovl2(M2C_UNK);                    /* extern */
extern M2C_UNK D_12E360;
extern M2C_UNK D_12E3A0;
extern M2C_UNK D_131398;
extern M2C_UNK D_F3748;
extern M2C_UNK D_F3780;

void func_80112FBC_ovl2(void **arg0) {
    void *sp18;
    void **sp24;
    s32 sp2C;
    s32 sp34;
    s32 temp_v0;
    void *temp_v0_2;

    sp24 = arg0;
    sp18 = *arg0;
    temp_v0 = func_80110820_ovl2(0xC5);
    if (temp_v0 != 0) {
        sp34 = 0x073FF100;
        temp_v0_2 = sp18;
        sp2C = 0xFCFFFFFF;
        sp18 = temp_v0_2 + 8;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 4) = &D_F3780;
        M2C_FIELD(temp_v0_2, s32 *, 0) = 0xDE000000;
        sp18 = temp_v0_2 + 0x10;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0xC) = &D_F3748;
        M2C_FIELD(temp_v0_2, s32 *, 8) = 0xDE000000;
        sp18 = temp_v0_2 + 0x18;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0x14) = &D_131398;
        M2C_FIELD(temp_v0_2, s32 *, 0x10) = 0xDE000000;
        sp18 = temp_v0_2 + 0x20;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0x1C) = &D_12E3A0;
        M2C_FIELD(temp_v0_2, s32 *, 0x18) = 0xDE000000;
        sp18 = temp_v0_2 + 0x28;
        M2C_FIELD(temp_v0_2, s32 *, 0x20) = 0xFD500000;
        M2C_FIELD(temp_v0_2, s32 *, 0x24) = (s32) (temp_v0 + 0x80000030);
        sp18 = temp_v0_2 + 0x30;
        M2C_FIELD(temp_v0_2, s32 *, 0x28) = 0xF5500000;
        M2C_FIELD(temp_v0_2, s32 *, 0x2C) = 0x07000000;
        sp18 = temp_v0_2 + 0x38;
        M2C_FIELD(temp_v0_2, s32 *, 0x30) = 0xE6000000;
        M2C_FIELD(temp_v0_2, s32 *, 0x34) = 0;
        sp18 = temp_v0_2 + 0x40;
        M2C_FIELD(temp_v0_2, s32 *, 0x38) = 0xF3000000;
        M2C_FIELD(temp_v0_2, s32 *, 0x3C) = 0x073FF100;
        sp18 = temp_v0_2 + 0x48;
        M2C_FIELD(temp_v0_2, s32 *, 0x40) = 0xE7000000;
        M2C_FIELD(temp_v0_2, s32 *, 0x44) = 0;
        sp18 = temp_v0_2 + 0x50;
        M2C_FIELD(temp_v0_2, s32 *, 0x48) = 0xF5401000;
        M2C_FIELD(temp_v0_2, s32 *, 0x4C) = 0;
        sp18 = temp_v0_2 + 0x58;
        M2C_FIELD(temp_v0_2, s32 *, 0x50) = 0xF2000000;
        M2C_FIELD(temp_v0_2, s32 *, 0x54) = 0x1FC07C;
        sp18 = temp_v0_2 + 0x60;
        M2C_FIELD(temp_v0_2, s32 *, 0x58) = 0x02180000;
        M2C_FIELD(temp_v0_2, s32 *, 0x5C) = 0xFFC00060;
        sp18 = temp_v0_2 + 0x68;
        M2C_FIELD(temp_v0_2, s32 *, 0x60) = 0x02180002;
        M2C_FIELD(temp_v0_2, s32 *, 0x64) = 0x07C00060;
        sp18 = temp_v0_2 + 0x70;
        M2C_FIELD(temp_v0_2, s32 *, 0x68) = 0x02180004;
        M2C_FIELD(temp_v0_2, s32 *, 0x6C) = 0xFFC00360;
        sp18 = temp_v0_2 + 0x78;
        M2C_FIELD(temp_v0_2, s32 *, 0x70) = 0x02180006;
        M2C_FIELD(temp_v0_2, s32 *, 0x74) = 0x07C00360;
        sp18 = temp_v0_2 + 0x80;
        M2C_FIELD(temp_v0_2, s32 *, 0x78) = 0x02140000;
        M2C_FIELD(temp_v0_2, s32 *, 0x7C) = 0;
        sp18 = temp_v0_2 + 0x88;
        M2C_FIELD(temp_v0_2, s32 *, 0x84) = 0x10000000;
        M2C_FIELD(temp_v0_2, s32 *, 0x80) = 0x02140002;
        sp18 = temp_v0_2 + 0x90;
        M2C_FIELD(temp_v0_2, s32 *, 0x8C) = 0x400;
        M2C_FIELD(temp_v0_2, s32 *, 0x88) = 0x02140004;
        sp18 = temp_v0_2 + 0x98;
        M2C_FIELD(temp_v0_2, s32 *, 0x90) = 0x02140006;
        M2C_FIELD(temp_v0_2, s32 *, 0x94) = 0x10000400;
        sp18 = temp_v0_2 + 0xA0;
        M2C_FIELD(temp_v0_2, s32 *, 0x9C) = 0x604;
        M2C_FIELD(temp_v0_2, s32 *, 0x98) = 0x07000206;
        sp18 = temp_v0_2 + 0xA8;
        M2C_FIELD(temp_v0_2, s32 *, 0xA0) = 0xDE000000;
        M2C_FIELD(temp_v0_2, M2C_UNK **, 0xA4) = &D_12E360;
        sp18 = temp_v0_2 + 0xB0;
        M2C_FIELD(temp_v0_2, s32 *, 0xA8) = 0xFCFFFFFF;
        M2C_FIELD(temp_v0_2, s32 *, 0xAC) = 0xFFFDF6FB;
        func_800DDEA4_ovl1(&sp18, 0x1F0, 0, 0x1DF, 0xEF);
        func_800DDEA4_ovl1(&sp18, 0, 0, 0x1DF, 0x18);
        func_800DDEA4_ovl1(&sp18, 0, 0xD8, 0x1DF, 0xEF);
        *sp24 = sp18;
    }
}