#include "common.h"

s32 func_800E4BEC_ovl1();
s32 osInvalDCache(s32, s32);
s32 osPfsReadWriteFile(s32 *, s32, s32, s32, s32, s32);
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;
extern s32 D_80104BD0;

/* func_800E56DC_ovl1 - name: pakReadImage()
 *
 * Reads the game's file into the Controller Pak's save image (osPfsReadWriteFile, flag 0). Returns the libultra
 * result.
 */
s32 func_800E56DC_ovl1(void) {
    osInvalDCache(D_80104BD0, 0x2300);
    D_80104BC8 = osPfsReadWriteFile(&D_80104B60, D_80104BCC, 0, 0, 0x2300, D_80104BD0);
    func_800E4BEC_ovl1();
    return D_80104BC8;
}
