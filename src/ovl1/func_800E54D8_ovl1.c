#include "common.h"

s32 osPfsAllocateFile(s32 *, s32, s32, s32 *, s32 *, s32, s32 *);
extern s32 D_800F5E54;
extern s32 D_800F5E64;
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;

/* func_800E54D8_ovl1 - name: pakCreateFile()
 *
 * Creates the game's file on the Controller Pak (osPfsAllocateFile, 0x2300 bytes; its number in D_80104BCC).
 * Returns the libultra result (also in D_80104BC8).
 *
 * Worth knowing:
 *   - The N64 C is void and leaves that result in v0, which func_800E5660_ovl1 reads.
 */
#ifdef TARGET_PC
/* PC: the N64 version is void and leaves osPfsAllocateFile's result in v0 (asm: no instruction writes v0 after the
 * jal); func_800E5660_ovl1 reads it, so the PC version returns it. */
s32 func_800E54D8_ovl1(void) {
    D_80104BC8 = osPfsAllocateFile(&D_80104B60, 0x3738, 0x4E573445, &D_800F5E54, &D_800F5E64, 0x2300, &D_80104BCC);
    return D_80104BC8;
}
#else
void func_800E54D8_ovl1(void) {
    D_80104BC8 = osPfsAllocateFile(&D_80104B60, 0x3738, 0x4E573445, &D_800F5E54, &D_800F5E64, 0x2300, &D_80104BCC);
}
#endif
