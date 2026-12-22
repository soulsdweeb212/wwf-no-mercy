#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name these overlay 3 variables D_8015832C_ovl3 and D_8015B9E0_ovl3 (they lie where overlay 2
 * has memory of its own); overlay 3 uses the same names, so both reach one variable each. */
#define D_8015832C D_8015832C_ovl3
#define D_8015B9E0 D_8015B9E0_ovl3
/* PC: D_801582A8 and D_8015B9EE are no variables of their own: D_801582A8 is the text id (+0x8) of the menus' cursor
 * D_801582A0 (four s32), D_8015B9EE the u16 at +0x6 of the 8 bytes at D_8015B9E8 (func_8013C200_ovl3's Item). */
extern s32 D_801582A0[4];
#define D_801582A8 D_801582A0[2]
extern u16 D_8015B9E8[4];
#define D_8015B9EE D_8015B9E8[3]
#else

extern s32 D_801582A8;
#endif
extern s16 D_8015832C;
extern s32 D_8015B9E0;
#ifndef TARGET_PC /* on PC, a macro above: D_8015B9E8[3] */
extern u16 D_8015B9EE;
#endif
s32 func_8012F518_ovl3(s32);
s32 func_8013BABC_ovl3(s32);

s32 func_8013F064_ovl3(void) {
    s32 r;

    switch (D_801582A8) {
    case 0x5117:
        D_8015B9EE = 0;
        r = func_8013BABC_ovl3(12);
        break;
    case 0x5118:
    case 0x5119:
        if (D_8015832C > 0) {
            D_8015832C--;
        }
        r = func_8012F518_ovl3(0);
        break;
    default:
        r = 0xF;
        break;
    }
    D_8015B9E0 = 0x403;
    return r;
}
