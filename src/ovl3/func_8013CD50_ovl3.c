#include "common.h"

s32 bzero(void *, s32);
extern s32 D_800A3E48;
extern u16 D_80159342;

s32 func_8013CD50_ovl3(s32 arg0) {
    u16 var_v0;

    if (arg0 >= 7) {
        var_v0 = D_80159342 | 0x20;
    } else {
        var_v0 = D_80159342 | 0x40;
    }
    D_80159342 = var_v0;
    bzero((arg0 * 0x34) + (((s8 *)&D_800A3E48 + 0x68)), 0x34);
    return 0;
}