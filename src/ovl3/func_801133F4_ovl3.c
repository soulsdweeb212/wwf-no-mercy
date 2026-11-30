#include "common.h"

u8 *func_80008184(s32, s32);
s32 func_800DF3BC_ovl1(s32, s32);
s32 func_80113394_ovl3(u8 *);
extern u8 D_801488B8;

u8 *func_801133F4_ovl3(void) {
    u8 *temp_v0;

    if ((func_800DF3BC_ovl1(0x3A, 0) == 0) || (temp_v0 = func_80008184(0x10000, 0x15), (temp_v0 == NULL))) {
        return &D_801488B8;
    }
    if (*temp_v0 == 0xFF) {
        func_80113394_ovl3(temp_v0);
    }
    return temp_v0;
}