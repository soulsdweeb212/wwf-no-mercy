#include "common.h"

extern s32 func_8000AE78();
extern u8 *func_8000B4B8();
extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
extern u8 D_800980DC[];
extern u8 D_800980D1[];

s32 func_8000A958(s32 a, s32 b) {
    s32 v = func_8000B4B8(func_8000AE78(), b)[0x4A];
    if (v < 0) {
        v = 0;
    } else if (v >= 0x28) {
        v = 0x23;
    }
    return v;
}

s32 func_8000A9A8(u32 a) {
    if (a < 0x24) {
        return (s32)(a * 0xFF) / 36;
    }
    switch (a) {
    case 36:
        return 0;
    case 37:
        return 0x6A;
    case 38:
        return 0xF7;
    default:
        return a == 0x27 ? 0x38 : 0;
    }
}

void *func_8000A900(void) {
    if (D_80047E90 != 0) {
        return func_8000B530() + 0x31;
    }
    return D_800980DC + func_8000A690() * 0x114;
}

void *func_8000A888(void) {
    if (D_80047E90 != 0) {
        return func_8000B530() + 0x15;
    }
    return D_800980D1 + func_8000A690() * 0x114;
}
