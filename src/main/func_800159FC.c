#include "common.h"

extern s8 D_80076278[];
#ifndef TARGET_PC /* on PC, the code uses port_decls.h's D_80091CC0: D_80091DB4 is unk18 of [0][1] */
extern u8 D_80091DB4[];
#endif
#ifdef TARGET_PC
void func_80014E44(s16, u8); /* PC: the types of its definition */
#else
extern s32 func_80014E44();
#endif

s16 func_800159FC(s16 a, s16 b) {
    if (b == 1) {
        if (D_80076278[a] < 0) {
#ifdef TARGET_PC
            func_80014E44(a, D_80091CC0[a][1].unk18 & 0x7F);
#else
            func_80014E44(a, D_80091DB4[a * 0x1810] & 0x7F);
#endif
        } else {
            b = 0;
        }
    } else {
#ifdef TARGET_PC
        func_80014E44(a, D_80091CC0[a][1].unk18 | 0x80);
#else
        func_80014E44(a, D_80091DB4[a * 0x1810] | 0x80);
#endif
    }
    return b;
}
