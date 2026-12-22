#include "common.h"

extern s8 D_801504BC[];
extern s32 D_801582A0;
#ifdef TARGET_PC
/* PC: D_801582A4 is no variable of its own: it is the row (+0x4) of the menus' cursor D_801582A0 (four s32). */
#define D_801582A4 (&D_801582A0)[1]
#else
extern s32 D_801582A4;
#endif

u16 func_8013E384_ovl3(s32 arg0) {
    s32 n = D_801504BC[D_801582A4 * 15 + D_801582A0];

    if (n < 0) {
        return arg0;
    }
    return n + 0x7C80;
}
