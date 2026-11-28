#include "common.h"

extern u8 *func_8000B530(void);
extern s32 func_8000A690(void);
extern s32 D_80047E90;
extern u8 D_800980DC[];
extern u8 D_800980D1[];

s32 func_8000A9A8(u32 a) {
    if (a < 0x24) {
        return (s32)(a * 0xFF) / 36;
    }
    if (a == 36) return 0;
    if (a == 37) return 0x6A;
    if (a == 38) return 0xF7;
    return a == 0x27 ? 0x38 : 0;
}

u8 *func_8000A900(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530() + 0x31;
    } else {
        p = D_800980DC + func_8000A690() * 0x114;
    }
    return p;
}

u8 *func_8000A888(void) {
    u8 *p;
    if (D_80047E90 != 0) {
        p = func_8000B530() + 0x15;
    } else {
        p = D_800980D1 + func_8000A690() * 0x114;
    }
    return p;
}
