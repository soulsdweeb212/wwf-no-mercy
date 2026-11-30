#include "common.h"

s32 *func_8000BBF0(u8);
s32 *func_800DDAE4_ovl1(u16, s32);
s32 *func_800DDC50_ovl1(u8, s32);
s32 *func_800DDE18_ovl1(u16, s32);
s32 *func_80127108_ovl3(u8);
extern s32 D_80158170;
extern s32 D_80158186;
extern u8 D_8015819C;
extern u8 D_8015819D;
extern u16 D_801581A0;
extern u16 D_801581A2;
extern u8 D_801581A4;

s32 *func_80127120_ovl3(s32 arg0) {
    s32 *var_v1;

    var_v1 = NULL;
    switch (arg0) {                                 /* irregular */
    case 0x8800:
    case 0x510D:
        var_v1 = &D_80158170;
        break;
    case 0x8802:
    case 0x510F:
        var_v1 = &D_80158186;
        break;
    case 0x8801:
    case 0x510E:
        if ((u8) D_8015819C < 0xAU) {
            var_v1 = func_8000BBF0(D_8015819C);
        }
        break;
    case 0x8803:
    case 0x5110:
        if (D_8015819D != 0) {
            var_v1 = func_80127108_ovl3(D_8015819D);
        }
        break;
    case 0x5111:
        var_v1 = func_800DDAE4_ovl1(D_801581A2, 0);
        break;
    case 0x5113:
        var_v1 = func_800DDE18_ovl1(D_801581A0, 0);
        break;
    default:
        var_v1 = func_800DDC50_ovl1(D_801581A4, 0);
        break;
    }
    return var_v1;
}