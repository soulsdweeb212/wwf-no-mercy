#include "common.h"

#ifdef TARGET_PC
/* PC: libultra's osWritebackDCache(addr, len) (func_80034440), which the port replaces (pc_rules.md 3.15). */
void func_80034440(void *addr, s32 len);
/* PC: libultra's osPfsReadWriteFile(pfs, file_no, flag, offset, size_in_bytes, data_buffer), which the port replaces
 * (pc_rules.md 3.15). */
s32 osPfsReadWriteFile(void *pfs, s32 file_no, u8 flag, s32 offset, s32 size_in_bytes, u8 *data_buffer);
#else
s32 func_80034440(s32, s32);
s32 osPfsReadWriteFile(s32 *, s32, s32, s32, s32, s32);
#endif
extern s32 D_80104B60;
extern s32 D_80104BC8;
extern s32 D_80104BCC;
#ifdef TARGET_PC
/* PC: D_80104BD0 holds the address of the Controller Pak's image (func_800E49FC_ovl1), an s32 on the N64. */
extern u8 *D_80104BD0;
#else
extern s32 D_80104BD0;
#endif

/* func_800E547C_ovl1 - name: pakWriteImage()
 *
 * Writes the Controller Pak's save image (0x2300 bytes at D_80104BD0) to the game's file (osPfsReadWriteFile, flag
 * 1). Returns the libultra result (also in D_80104BC8).
 *
 * Worth knowing:
 *   - The N64 C is void and leaves that result in v0, which func_800E5660_ovl1 and func_800E58E0_ovl1 read.
 */
#ifdef TARGET_PC
/* PC: the N64 version is void and leaves osPfsReadWriteFile's result in v0 (asm: no instruction writes v0 after the
 * jal); func_800E5660_ovl1 and func_800E58E0_ovl1 read it, so the PC version returns it. */
s32 func_800E547C_ovl1(void) {
    func_80034440(D_80104BD0, 0x2300);
    D_80104BC8 = osPfsReadWriteFile(&D_80104B60, D_80104BCC, 1, 0, 0x2300, D_80104BD0);
    return D_80104BC8;
}
#else
void func_800E547C_ovl1(void) {
    func_80034440(D_80104BD0, 0x2300);
    D_80104BC8 = osPfsReadWriteFile(&D_80104B60, D_80104BCC, 1, 0, 0x2300, D_80104BD0);
}
#endif
