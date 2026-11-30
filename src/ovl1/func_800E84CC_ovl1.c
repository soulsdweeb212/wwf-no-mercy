#include "common.h"

extern u16 D_800F6734[];
extern u8 D_800F6768[];
extern u16 *D_800F8808;

u16 func_800E84CC_ovl1(s32 arg0) {
    s32 j;
    s32 i;
    s32 cnt;
    s32 idx;
    s32 r;
    u16 *p;
    s32 ret;

    ret = 0;
    if (arg0 != 0) {
        if (arg0 % 10 != 0) {
            arg0 -= arg0 % 10;
        }
        for (j = 0; j < 0x8A; j++) {
            cnt = D_800F8808[j * 2 + 2];
            idx = D_800F8808[j * 2 + 1] + 1;
            p = &D_800F8808[D_800F8808[0] * 2 + idx];
            for (i = 0; i < cnt; i++) {
                if (p[i] == arg0) {
                    r = D_800F6768[j];
                    break;
                }
            }
        }
        ret = D_800F6734[r];
    }
    return ret;
}
