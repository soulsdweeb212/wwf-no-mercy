#include "common.h"

/* Originally func_8002F3D4 (its address name in decompdecomp's split assembly); the name __osPiGetAccess comes from decompdecomp's symbol list. */

extern s32 D_80053460;
extern u8 D_8008E6E0[];
extern u8 D_800A4020[];
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80036E00(void *, s32, s32);

void __osPiGetAccess(void) {
    s32 sp10;

    if (D_80053460 == 0) {
        D_80053460 = 1;
        func_80036B60(D_8008E6E0 + 0x15940, D_8008E6E0, 1);
        func_80036E00(D_800A4020, 0, 0);
    }
    func_80036CD0(D_8008E6E0 + 0x15940, &sp10, 1);
}
