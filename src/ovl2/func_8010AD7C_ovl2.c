#include "common.h"

s16 func_80018220(s16);
extern s8 D_8009FE6C;
extern s32 D_800A10D4;
extern u16 D_800A8730;
extern u8 D_800A8731;
extern u8 D_801257E0[];
extern u8 D_801257F0[];
extern u8 D_801257F8[];

/* func_8010AD7C_ovl2 - name: playChosenSounds()
 *
 * Steps through four sound numbers, one a call, by the step D_800A10D4: 0 D_801257E0[the low byte of D_800A8730],
 * 1 D_801257F0[its high byte], 2 D_801257F8[D_8009FE6C], 3 the number 0x73, 4 none (0xB3). Each number goes to
 * func_80018220 and the step moves on. Returns 0 once the step reaches 5, else -1. A step runs only when
 * func_80018220(-1) is below 0.
 *
 * Worth knowing:
 *   - In this game func_80018220 does nothing and returns -1, so every call runs a step and nothing plays; that the
 *     numbers were sounds (inferred: an announcer's words) follows only from how they are used.
 *   - The C reads the low byte as the byte D_800A8731 (the second byte of D_800A8730 in memory).
 */
s32 func_8010AD7C_ovl2(void) {
    s32 v = 0xB3;

    if (func_80018220(-1) < 0) {
    switch (D_800A10D4) {
    case 0:
        v = D_801257E0[D_800A8731];
        break;
    case 1:
        v = D_801257F0[D_800A8730 >> 8];
        break;
    case 2:
        v = D_801257F8[D_8009FE6C];
        break;
    case 3:
        v = 0x73;
        break;
    }
    D_800A10D4++;
    if (v != 0xB3) {
        func_80018220(v);
    }
    if (D_800A10D4 >= 5) {
        return 0;
    }
    }
    return -1;
}
