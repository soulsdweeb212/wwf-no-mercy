#include "common.h"

extern u8 D_800F7F94[];
extern u16 *D_800F8804;

u8 func_800E7610_ovl1(s32 arg0) {
    if (arg0 < 0) {
        return 0;
    }
    return D_800F7F94[D_800F8804[arg0]];
}
