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

/* Only calls func_80108C54_ovl3. */
void func_80106798_ovl3(void) {
    func_80108C54_ovl3();
}
#endif
