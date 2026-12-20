#include "common.h"

extern s32 D_800A10B0;
extern s32 D_800A10D4;
extern s32 D_800A872C;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_800A9344, the list of 12 bytes whose first two these are */
extern s8 D_800A9344;
extern u8 D_800A9345;
#endif
extern s32 D_800A93C4;
extern s32 D_800A9418;

/* func_801068F8_ovl2 - name: queueScreen(screen)
 *
 * Starts the list D_800A9344 with the one entry screen (ended by 0xFF in D_800A9345), sets overlay 1's dialog answer
 * D_800A9418 to 9 and the screen number D_800A872C to 0x23, clears D_800A10D4 and D_800A93C4, and sets the mode
 * D_800A10B0 to 0x22.
 *
 * Terms:
 *   D_800A9344   a list of bytes ended by 0xFF (12 bytes, up to D_800A9350); finishScreenAfterFade
 *                (func_8010B454_ovl2) drops its first entry when D_800A9418 is 9.
 *
 * Worth knowing:
 *   - What the entries stand for is not known (inferred: screens or dialogs still to show).
 */
void func_801068F8_ovl2(s32 arg0) {
#ifdef TARGET_PC
    /* PC: D_800A9345 is the list's second byte: 0xFF ends the list after the one entry written below. */
    D_800A9344[1] = 0xFF;
#else
    D_800A9345 = 0xFF;
#endif
    D_800A9418 = 9;
    D_800A872C = 0x23;
#ifdef TARGET_PC
    /* PC: the list's first byte, as above. */
    D_800A9344[0] = arg0;
#else
    D_800A9344 = arg0;
#endif
    D_800A10D4 = 0;
    D_800A93C4 = 0;
    D_800A10B0 = 0x22;
}
