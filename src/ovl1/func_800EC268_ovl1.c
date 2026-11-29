#include "common.h"

void func_800EBA98_ovl1(u8 *, s32);
s32 func_800EC1C4_ovl1(s32);
extern u16 *D_800F8D84[];

u16 func_800EC268_ovl1(s32 arg0) {
    u8 sp10[0x40];
    u16 *tbl;
    s32 n;
    s32 i;

    tbl = D_800F8D84[arg0 & 0xF];
    for (n = 0; tbl[n] != 0; n++) {
        sp10[n] = n;
    }
    for (i = 0; i < n; i++) {
        func_800EBA98_ovl1(sp10, n);
    }
    for (i = 0; i < n; i++) {
        if (func_800EC1C4_ovl1(tbl[sp10[i]]) != 0) {
            return tbl[sp10[i]];
        }
    }
    return tbl[sp10[n - 1]];
}
