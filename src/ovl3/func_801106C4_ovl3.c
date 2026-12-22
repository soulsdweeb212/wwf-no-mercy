#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_8015B9E0_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_8015B9E0 D_8015B9E0_ovl3
#endif

#ifdef TARGET_PC
/* PC: D_80106640 is no variable of its own: +0x08 of overlay 1's PadRecord D_80106638. */
#define D_80106640 (D_80106638.unk8)
#else
extern u16 D_80106640;
#endif
extern s32 D_8015B9E0;

s32 func_801106C4_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    s32 hi = 0;
    s32 lo = 0;
    s32 old = arg0;

    arg1 -= 0x5104;
    switch (arg1) {
        case 0:
            lo = 0x3C;
            hi = 0x63;
            break;
        case 1:
            lo = 0xC8;
            hi = 0x19B;
            break;
        case 2:
        case 3:
            hi = 0x3F;
            break;
        case 4:
            hi = 0x39;
            break;
        case 5:
            break;
    }
    /* the parameter is reused for the buttons (it keeps register a1) */
    arg1 = D_80106640;
    if (arg1 & 0x28) {
        arg0--;
    } else if (arg1 & 0x14) {
        arg0++;
    }
    if (arg0 > hi) {
        arg0 = arg2 ? hi : lo;
    }
    if (arg0 < lo) {
        arg0 = arg2 ? lo : hi;
    }
    if (old != arg0) {
        D_8015B9E0 = 0x404;
    }
    return arg0;
}
