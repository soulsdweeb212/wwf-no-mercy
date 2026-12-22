#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

s32 bzero(void *, s32);
extern s32 D_800A3E48;
#ifdef TARGET_PC
/* PC: D_80159342 is no variable of its own: it is +0xA of screen 13 of D_80158360. */
#define D_80159342 (D_80158360[13].unkA)
#else
extern u16 D_80159342;
#endif

s32 func_8013CD50_ovl3(s32 arg0) {
    u16 flags;

    if (arg0 >= 7) {
        flags = D_80159342 | 0x20;
    } else {
        flags = D_80159342 | 0x40;
    }
    D_80159342 = flags;
    bzero((arg0 * 0x34) + (((s8 *)&D_800A3E48 + 0x68)), 0x34);
    return 0;
}
