#include "common.h"

s32 func_8000AAF4(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000BBD0 (it returns a u8) */
s32 func_8000BBD0(s32, s32);
#endif
extern s32 D_800A4038[];
extern s32 D_800A8958[];
extern s32 D_800A872C;
extern s32 D_80133B94;

s32 func_80108CA8_ovl2(s32 arg0) {
    s32 r = func_8000AAF4(D_800A4038[D_80133B94], D_800A8958[D_80133B94]);

    if (r < 0) {
        return 0;
    }
    switch (D_800A872C) {
    case 3:
    case 9:
    case 15:
    case 21:
        if (func_8000BBD0(D_800A4038[D_80133B94], D_800A8958[D_80133B94]) == 0x16) {
            return 0;
        }
        if (r == 0x17) {
            if (arg0 < 0x5A) {
                return 0;
            }
        } else if (arg0 < 2) {
            return 0;
        }
        break;
    }
    return r;
}
