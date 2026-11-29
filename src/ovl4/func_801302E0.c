#include "common.h"

extern s8 D_8014DB28[];
s32 func_8013061C(u8 *arg0, s32 arg1);
s32 func_801302E0(u8 *arg0) {
    s32 base;
    u16 t = *(u16 *)(arg0 + 0xA6);
    if ((u32)(t - 0x2DE8) < 0x2A) base = 0x2DE8;
    else if ((u32)(t - 0x2E15) < 0x18) base = 0x2E15;
    else return 0;
    return D_8014DB28[(*(s16 *)(arg0 + 0xA6) - base) % 6] >= *(s16 *)(arg0 + 0xA4);
}
