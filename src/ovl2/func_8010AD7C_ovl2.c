#include "common.h"

s16 func_80018220(s16);
#ifdef TARGET_PC
/* PC: D_8009FE6C is the s8 at +0x80 of D_8009FDEC, the only variable there (docs/port.md, "Names inside other
 * objects"). */
extern s8 D_8009FDEC[];
#define D_8009FE6C D_8009FDEC[0x80]
#else
extern s8 D_8009FE6C;
#endif
extern s32 D_800A10D4;
extern u16 D_800A8730;
#ifndef TARGET_PC /* on PC, D_800A8731 is read as the low byte of D_800A8730 */
extern u8 D_800A8731;
#endif
extern u8 D_801257E0[];
extern u8 D_801257F0[];
extern u8 D_801257F8[];

s32 func_8010AD7C_ovl2(void) {
    s32 v = 0xB3;

    if (func_80018220(-1) < 0) {
    switch (D_800A10D4) {
    case 0:
#ifdef TARGET_PC
        /* PC: the N64 reads the byte at 0x800A8731, the second byte of the 16-bit D_800A8730 (func_800EA774_ovl1
         * writes the two bytes as one number). In the N64's byte order that is the number's low 8 bits. */
        v = D_801257E0[D_800A8730 & 0xFF];
#else
        v = D_801257E0[D_800A8731];
#endif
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
