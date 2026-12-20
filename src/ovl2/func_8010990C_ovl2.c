#include "common.h"

extern s32 D_80106370;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80106450[4]; D_80106454 is its entry 1 */
extern s32 D_80106450;
extern s32 D_80106454;
#endif
extern s32 D_80106464;

/* func_8010990C_ovl2 - name: choosePaths()
 *
 * Gives wrestlers 0 and 1 their paths (D_80106450, D_80106454): 3 and 4 when D_80106370 is above 0; otherwise
 * wrestler 0 gets path 2 when bit 0x2000 of D_80106464 is set, else 0, and wrestler 1 path 1 when D_80106370 is
 * below 0, -1 when it is 0 (inferred: no path).
 */
#ifdef TARGET_PC
/* PC: D_80106450 and D_80106454 are entries 0 and 1 of the array D_80106450 (port_decls.h): the paths of wrestlers 0
 * and 1. Five of the function's lines name them, so the PC version stands whole. */
void func_8010990C_ovl2(void) {
    s32 dir;

    if (D_80106370 > 0) {
        D_80106450[0] = 3;
        dir = 4;
    } else if (D_80106370 != 0) {
        if (D_80106464 & 0x2000) {
            D_80106450[0] = 2;
            dir = 1;
        } else {
            D_80106450[0] = 0;
            dir = 1;
        }
    } else if (D_80106464 & 0x2000) {
        D_80106450[0] = 2;
        dir = -1;
    } else {
        D_80106450[0] = 0;
        dir = -1;
    }
    D_80106450[1] = dir;
}
#else
void func_8010990C_ovl2(void) {
    s32 dir;

    if (D_80106370 > 0) {
        D_80106450 = 3;
        dir = 4;
    } else if (D_80106370 != 0) {
        if (D_80106464 & 0x2000) {
            D_80106450 = 2;
            dir = 1;
        } else {
            D_80106450 = 0;
            dir = 1;
        }
    } else if (D_80106464 & 0x2000) {
        D_80106450 = 2;
        dir = -1;
    } else {
        D_80106450 = 0;
        dir = -1;
    }
    D_80106454 = dir;
}
#endif
