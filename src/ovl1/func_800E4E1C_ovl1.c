#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E5324_ovl1 */
s32 func_800E5324_ovl1();
#endif
extern u8 D_800457B4;
extern s32 D_80104BC8;

/* func_800E4E1C_ovl1 - name: pakSelect(channel)
 *
 * Starts the Controller Pak of port channel (func_800E5324_ovl1) unless it is the one open already (D_800457B4), and
 * notes it open when that worked. Returns 0, or the libultra error (also in D_80104BC8).
 *
 * Worth knowing:
 *   - The N64 C calls func_800E5324_ovl1 without an argument; channel stays in a0.
 */
#ifdef TARGET_PC
/* PC: the N64 calls func_800E5324_ovl1 without naming an argument and passes it channel, left in a0 (asm: channel is
 * copied to s0 and a0 is not written before the jal). The PC passes it by name. */
s32 func_800E4E1C_ovl1(s32 channel) {
    if (D_800457B4 != channel) {
        D_80104BC8 = func_800E5324_ovl1(channel);
        if (D_80104BC8 == 0) {
            D_800457B4 = channel;
        }
        return D_80104BC8;
    }
    return 0;
}
#else
s32 func_800E4E1C_ovl1(s32 arg0) {
    if (D_800457B4 != arg0) {
        D_80104BC8 = func_800E5324_ovl1();
        if (D_80104BC8 == 0) {
            D_800457B4 = arg0;
        }
        return D_80104BC8;
    }
    return 0;
}
#endif
