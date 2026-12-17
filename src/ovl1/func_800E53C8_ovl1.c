#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E52EC_ovl1(s32);
#ifdef TARGET_PC
/* PC: libultra's osPfsInitPak(queue, pfs, channel), which the port replaces (pc_rules.md 3.15). */
s32 osPfsInitPak(void *queue, void *pfs, s32 channel);
#else
s32 osPfsInitPak(s32, s32 *, s32);
#endif
#ifdef TARGET_PC
/* PC: D_800F6138 holds the address of the controllers' message queue (func_800E4BA4_ovl1), an s32 on the N64. */
extern s32 *D_800F6138;
#else
extern s32 D_800F6138;
#endif
extern s32 D_80104B60;
extern s32 D_80104BC8;

/* func_800E53C8_ovl1 - name: pakStartWithBus(channel)
 *
 * pakStart (func_800E5324_ovl1) between taking and freeing the bus, without forgetting the open channel.
 */
s32 func_800E53C8_ovl1(s32 arg0) {
    s32 ret;
    s32 err;

    func_800E4BA4_ovl1();
    ret = osPfsInitPak(D_800F6138, &D_80104B60, arg0);
    D_80104BC8 = ret;
    if (ret == 0xB) {
        err = func_800E52EC_ovl1(arg0);
        if (err != 0) {
            D_80104BC8 = err;
        }
    }
    func_800E4BC8_ovl1();
    return D_80104BC8;
}
