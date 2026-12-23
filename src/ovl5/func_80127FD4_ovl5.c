#include "common.h"

#ifdef TARGET_PC
/* PC: port_decls.h declares func_8000093C; func_80127AD0_ovl5's definition takes a u8 and returns nothing. */
void func_80127AD0_ovl5(s32 arg0, u8 arg1);
#else
s32 func_8000093C(s32);
s32 func_80127AD0_ovl5(s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801409D4_ovl5 */
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
#endif
s32 func_80145754_ovl5();
#ifdef TARGET_PC
/* PC: D_801506B0 holds the address of a heap block of 16-bit move ids (func_80127BD0_ovl5). */
extern s16 *D_801506B0;
#else
extern s32 D_801506B0;
#endif

void func_80127FD4_ovl5(void) {
    func_801409D4_ovl5(1, 0, 0, 0x80, 0, 3);
    func_80127AD0_ovl5(3, 0);
    func_80145754_ovl5();
    func_801409D4_ovl5(1, 0xD, 0xF, 5, 0, 0);
    func_801409D4_ovl5(0, 0x4F, 0xF, 5, 0, 0);
    if (D_801506B0 != 0) {
        func_8000093C(D_801506B0);
        D_801506B0 = 0;
    }
}
