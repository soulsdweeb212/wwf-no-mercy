#include "common.h"

s32 func_80036110(void);
s32 func_80111EF4_ovl2(u8, u8 *, s32);
extern u8 D_8012EB61[0x14D];

/* Copies 0x13 letters of the scrolling text, from arg2 on; letters further than arg1 - 0x20 into their word are scrambled. */
void func_80111F74_ovl2(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *tab = D_8012EB61;
    s32 c = 0;
    s32 i;
    s32 r;

    while (tab[arg2 - c - 1] != 0) {
        c++;
    }
    for (i = 0; i < 0x13; i++, arg2++) {
        if (arg2 >= sizeof(D_8012EB61)) {
            arg2 -= sizeof(D_8012EB61);
        }
        if (arg1 - c < 0x20) {
            r = func_80036110() % 24 + 1;
        } else {
            r = 0;
        }
        c++;
        if (func_80111EF4_ovl2(tab[arg2], &arg0[i], r) != 0) {
            c = 0;
        }
    }
    arg0[i] = 0;
}
