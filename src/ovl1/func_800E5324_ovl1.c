#include "common.h"

s32 func_800E52EC_ovl1(s32);
#ifdef TARGET_PC
/* PC: libultra's osPfsInitPak(queue, pfs, channel), which the port replaces (pc_rules.md 3.15). */
s32 osPfsInitPak(void *queue, void *pfs, s32 channel);
#else
s32 osPfsInitPak(s32, void *, s32);
#endif
extern u8 D_800457B4;
#ifdef TARGET_PC
/* PC: D_800F6138 holds the address of the controllers' message queue (func_800E4BA4_ovl1), an s32 on the N64. */
extern s32 *D_800F6138;
#else
extern s32 D_800F6138;
#endif
extern u8 D_80104B60[];
extern s32 D_80104BC8;

/* func_800E5324_ovl1 - name: pakStart(channel)
 *
 * Starts the Controller Pak of port channel (osPfsInitPak). When another device answers (error 0xB) it checks for a
 * Rumble Pak (func_800E52EC_ovl1), returns that and forgets the open channel. Returns 0 or the error (D_80104BC8).
 */
s32 func_800E5324_ovl1(s32 arg0) {
    s32 r;

    D_80104BC8 = osPfsInitPak(D_800F6138, D_80104B60, arg0);
    if (D_80104BC8 == 0xB) {
        r = func_800E52EC_ovl1(arg0);
        if (r != 0) {
            D_80104BC8 = r;
            D_800457B4 = 0xFF;
        }
    }
    return D_80104BC8;
}
