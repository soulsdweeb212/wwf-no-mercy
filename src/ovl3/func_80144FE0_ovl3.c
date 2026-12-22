#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: D_8015B42A is no variable of its own: it is +0xA of screen 40 of D_80158360 (stored into, so its u16 gives the
 * N64's bytes). */
#define D_8015B42A (D_80158360[40].unkA)
#else
extern s16 D_8015B42A;
#endif

s32 func_80144FE0_ovl3(s16 arg0) {
    D_8015B42A = arg0;
    return 0x28;
}
