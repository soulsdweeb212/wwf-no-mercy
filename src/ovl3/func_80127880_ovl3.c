#include "common.h"

extern u8 D_800F5384[];
extern u16 D_800F50D2[][6];

s32 func_80127880_ovl3(s32 arg0, s32 arg1) {
    switch (arg0) {
    case 2:
        return arg1 + 0xF1FC;
    case 3:
        return arg1 + 0xF23C;
    default:
        return D_800F50D2[D_800F5384[arg1]][0];
    }
}
