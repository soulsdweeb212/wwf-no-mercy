#include "common.h"

void func_801256FC_ovl5(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4);

void func_801350D4_ovl5(s32 arg0, s32 arg1) {
    u8 tbl[6] = {1, 1, 1, 1, 1, 1};
    s32 i;

    for (i = 0; i < 4; i++) {
        func_801256FC_ovl5(arg0, i, arg1, i, tbl);
    }
}
