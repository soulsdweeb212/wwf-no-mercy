#include "common.h"

s32 func_800E7188_ovl1(void);
s32 func_800E75E0_ovl1(s32, s32);
extern u8 *D_800F87EC[];
extern u8 *D_800F8800;
extern u16 *D_800F8804;

void *func_800E83A0_ovl1(s32 arg0, s32 arg1) {
    s32 v;
    u8 *base;
    u16 *p1;

    if (func_800E7188_ovl1() == 0 || ((arg0 < 0) & (arg1 < 0))) {
        return NULL;
    }
    if (arg1 < 0) {
        p1 = (u16 *)(arg0 * 2 + (s32)D_800F8800);
        base = D_800F8800;
    } else {
        if (arg0 >= 0) {
            v = func_800E75E0_ovl1(arg0, arg1);
        } else {
            v = D_800F8804[arg1];
        }
        p1 = (u16 *)((v & 0x1FF) * 2 + (s32)D_800F87EC[v >> 9]);
        base = D_800F87EC[v >> 9];
    }
    return base + *p1;
}
