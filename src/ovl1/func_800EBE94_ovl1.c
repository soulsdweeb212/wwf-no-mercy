#include "common.h"

#ifdef TARGET_PC
/* PC: D_80097EEC is the four wrestler ids at +0x2C of the run record D_80097EC0 (port_decls.h, RunRecord), the only
 * variable there. */
extern RunRecord D_80097EC0;
#define D_80097EEC D_80097EC0.unk2C
#else
extern u16 D_80097EEC[];
#endif
extern u16 D_800BD4D0[];

s32 func_800EBE94_ovl1(s32 arg0, s32 arg1) {
    s32 i;

    if (arg1 != 0) {
        for (i = 0; i < 0x65; i++) {
            if (arg0 == D_800BD4D0[i]) {
                return 0;
            }
        }
        return -1;
    }
    for (i = 0; i < 4; i++) {
        if (arg0 == D_80097EEC[i]) {
            return 0;
        }
    }
    return -1;
}
