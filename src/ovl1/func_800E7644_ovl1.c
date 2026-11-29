#include "common.h"

u16 *func_800DF3BC_ovl1(s32, s32);

void *func_800E7644_ovl1(u32 arg0) {
    u16 *p;

    if (arg0 < 5) {
        p = func_800DF3BC_ovl1(0x70, 0);
        if (p != NULL) {
            return (u8 *)p + p[arg0];
        }
    }
    return NULL;
}
