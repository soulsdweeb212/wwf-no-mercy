#include "common.h"

void func_800DDFA4_ovl1(s32 *, s32, s32, s32, s32);

void func_800DE424_ovl1(s32 *arg0, s32 arg1, s16 *arg2) {
    s16 sp18[4];
    s32 sp20;
    s32 flag;
    s32 i;

    flag = 0;
    sp20 = *arg0;
    for (i = 0; i < 3; i++) {
        if (arg2[i] >= 0x80) {
            sp18[i] = (arg2[i] & 0x7F) * 2;
            flag = 0xFF;
        } else {
            sp18[i] = 0;
        }
    }
    if (sp18[0] != 0 || sp18[1] != 0 || sp18[2] != 0) {
        func_800DDFA4_ovl1(&sp20, sp18[0], sp18[1], sp18[2], flag);
    }
    *arg0 = sp20;
}
