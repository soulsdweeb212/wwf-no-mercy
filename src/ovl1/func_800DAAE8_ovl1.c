#include "common.h"

s32 func_800DA26C_ovl1();
s32 func_800DA568_ovl1();
s32 func_800DA90C_ovl1();
s32 func_800DD668_ovl1(s32, s32, s32);
s32 func_800DEC64_ovl1(s32);
s32 func_800E1A54_ovl1(s32);
s32 func_80106798_ovl2();
extern u8 D_80097FD8;
extern s32 D_800F2950;
extern s32 D_80106428;
extern s32 D_801064C0;

s32 func_800DAAE8_ovl1(void) {
    s32 temp_v0;

    D_80106428 = (s32) (D_801064C0 + 1) / 2;
    func_800DD668_ovl1(D_801064C0, 0x190, 8);
    func_800DA90C_ovl1();
    temp_v0 = func_80106798_ovl2();
    if (temp_v0 != 0) {
        func_800DA26C_ovl1();
    } else {
        if (D_80097FD8 != 2) {
            func_800DEC64_ovl1(D_800F2950);
            if (D_80097FD8 != 2) {
                func_800E1A54_ovl1(0);
            }
        }
        func_800DA568_ovl1();
    }
    D_800F2950 += 1;
    return temp_v0;
}