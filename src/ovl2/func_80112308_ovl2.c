#include "common.h"

s32 func_80036110(void);
s32 func_80111EF4_ovl2(u8, u8 *, s32);
extern u8 D_8012ED5C[];
extern u8 D_8014B690[];

u8 *func_80112308_ovl2(s32 arg0) {
    u8 *p = D_8014B690;
    u8 *text = D_8012ED5C;
    s32 i;
    s32 r;

    if (arg0 >= 0x3C) {
        D_8014B690[0] = '@';
        D_8014B690[1] = 'W';
        p += 2;
        if (arg0 >= 0x6C) {
            arg0 = 0x9C;
        }
    }
    for (i = 0; i < 8; i++) {
        if (arg0 - i * 12 < 0x3C) {
            r = func_80036110() % 24 + 1;
        } else {
            r = 0;
        }
        func_80111EF4_ovl2(text[i], p++, r);
        if (arg0 - i * 12 >= 0x3C && arg0 - (i + 1) * 12 < 0x3C) {
            p[0] = '@';
            p[1] = 'D';
            p += 2;
        }
    }
    *p = 0;
    return D_8014B690;
}
