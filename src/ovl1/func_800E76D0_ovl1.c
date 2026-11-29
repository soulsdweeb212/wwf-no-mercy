#include "common.h"

void bzero(void *, s32);
s32 func_800E7698_ovl1(s32, s32, s32);
extern u8 D_800F6B68[];
extern u8 *D_800F6ED8[];
extern u8 *D_8010644C;

void func_800E76D0_ovl1(s32 arg0, s32 arg1) {
    u8 *p;
    s32 c;
    s32 j;

    if ((u32)arg0 >= 4) {
        arg0 = 0;
    }
    bzero(D_8010644C, 0x2C0);
    if (arg0 >= 3) {
        c = 1;
    } else {
        p = D_800F6ED8[arg0];
        c = *p;
    }
    do {
        if (func_800E7698_ovl1(c, arg0, arg1) != 0) {
            for (j = 0; j < 4; j++) {
                D_8010644C[c * 4 + j] = D_800F6B68[c * 5 + j];
            }
        }
        if (arg0 >= 3) {
            c++;
        } else {
            p++;
            c = *p;
        }
    } while ((c != 0) & (c < 0xB0));
}
