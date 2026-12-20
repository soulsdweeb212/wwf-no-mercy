#include "common.h"

#ifdef TARGET_PC
/* PC: D_80097EEC is the first of the four wrestler ids at +0x2C of the run record D_80097EC0 (port_decls.h,
 * RunRecord), the only variable there. */
extern RunRecord D_80097EC0;
#define D_80097EEC D_80097EC0.unk2C[0]
#else
extern u16 D_80097EEC;
#endif
extern s32 D_800A4038[];

s32 func_800ED820_ovl1(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800A4038[i] == D_80097EEC) {
            return i;
        }
    }
    return 0;
}
