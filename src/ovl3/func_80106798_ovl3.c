#include "common.h"

#ifdef TARGET_PC
/* PC: func_80108C54_ovl3 returns the frame's result (-1 when the menus are over, else 0). The N64 entry is void, but
 * nothing after its jal writes v0, so overlay 1's caller func_800DAAE8_ovl1 reads that result; the PC returns it. */
s32 func_80108C54_ovl3(void);

s32 func_80106798_ovl3(void) {
    s32 frameResult = func_80108C54_ovl3();
    return frameResult;
}
#else
void func_80108C54_ovl3(void);

/* func_80106798_ovl3 - name: menusRunFrame()
 *
 * Overlay 3's third entry: overlay 1 calls the address 0x80106798 once a frame while overlay 3 is loaded in the second
 * slot, and this runs one frame of the menus (func_80108C54_ovl3).
 *
 * Worth knowing:
 *   - Declared void, but its caller func_800DAAE8_ovl1 reads the frame's result in v0: -1 when the menus are over (a
 *     match or another part of the game is next), else 0. No instruction after the jal writes v0, so
 *     func_80108C54_ovl3's result is what it reads.
 */
void func_80106798_ovl3(void) {
    func_80108C54_ovl3();
}
#endif
