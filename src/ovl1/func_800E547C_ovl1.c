#include "common.h"

s32 func_80034440(s32, s32);
s32 osPfsReadWriteFile(s32 *, s32, s32, s32, s32, s32);
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;
extern s32 D_80104BD0;

/* func_800E547C_ovl1 - name: pakWriteImage()
 *
 * Writes the Controller Pak's save image (0x2300 bytes at D_80104BD0) to the game's file (osPfsReadWriteFile, flag
 * 1). Returns the libultra result (also in D_80104BC8).
 *
 * Worth knowing:
 *   - The N64 C is void and leaves that result in v0, which func_800E5660_ovl1 and func_800E58E0_ovl1 read.
 */
void func_800E547C_ovl1(void) {
    func_80034440(D_80104BD0, 0x2300);
    D_80104BC8 = osPfsReadWriteFile(&D_80104B60, D_80104BCC, 1, 0, 0x2300, D_80104BD0);
}
