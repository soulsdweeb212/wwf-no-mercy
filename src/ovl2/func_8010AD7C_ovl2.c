#include "common.h"

s16 func_80018220(s16);
extern s8 D_8009FE6C;
extern s32 D_800A10D4;
extern u16 D_800A8730;
extern u8 D_800A8731;
extern u8 D_801257E0[];
extern u8 D_801257F0[];
extern u8 D_801257F8[];

s32 func_8010AD7C_ovl2(void) {
    s32 v = 0xB3;

    if (func_80018220(-1) < 0) {
    switch (D_800A10D4) {
    case 0:
        v = D_801257E0[D_800A8731];
        break;
    case 1:
        v = D_801257F0[D_800A8730 >> 8];
        break;
    case 2:
        v = D_801257F8[D_8009FE6C];
        break;
    case 3:
        v = 0x73;
        break;
    }
    D_800A10D4++;
    if (v != 0xB3) {
        func_80018220(v);
    }
    if (D_800A10D4 >= 5) {
        return 0;
    }
    }
    return -1;
}
