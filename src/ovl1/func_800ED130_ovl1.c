#include "common.h"

extern u8 D_80097EC0[];
extern u8 D_800F8FA4[];

/* func_800ED130_ovl1 - name: setCurrentMatch(match)
 *
 * Makes row `match` of the run's matches (D_800F8FA4, 0x12 bytes a row) the current one: its number into run record
 * +0x14 and its address into +0x54.
 */
void func_800ED130_ovl1(s32 arg0) {
    u8 *p = D_800F8FA4 + arg0 * 0x12;

    *(s16 *)(D_80097EC0 + 0x14) = arg0;
    *(u8 **)(D_80097EC0 + 0x54) = p;
}
