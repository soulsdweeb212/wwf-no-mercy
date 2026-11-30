#include "common.h"

void func_80018220(s16);
extern u16 D_800A8730;
extern u8 D_80125808[];

void func_8010AC9C_ovl2(s32 arg0) {
    s32 i;

    switch (D_800A8730 >> 8) {
    case 5:
        i = arg0 + 0xA;
        break;
    case 6:
        i = arg0 + 0xC;
        break;
    case 7:
        i = arg0 + 0x10;
        break;
    default:
        i = -1;
        break;
    }
    if (i >= 0) {
        u8 v = D_80125808[i];

        if (v != 0xB3) {
            func_80018220(v);
        }
    }
}
