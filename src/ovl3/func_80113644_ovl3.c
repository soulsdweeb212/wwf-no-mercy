#include "common.h"

u8 *func_80113590_ovl3(u8 *, s32, s32, s32, s32);
extern s32 D_8014A3E4;
extern u8 D_80156770[6][0x40];

u8 *func_80113644_ovl3(s32 unused, s32 page) {
    s32 i;
    s32 j;
    s32 n;
    u8 *p;
    u8 buf[0x10]; /* unused */

    if (D_8014A3E4 != page + 0x700) {
        D_8014A3E4 = page + 0x700;
        n = page * 5 + 0x79E;
        for (i = 0; i < 6; i++) {
            p = D_80156770[i];
            for (j = 0; j < 5; j++, n++) {
                p = func_80113590_ovl3(p, n, 0, 4, 0x2C);
            }
            *p = 0;
        }
    }
    return D_80156770[0];
}
