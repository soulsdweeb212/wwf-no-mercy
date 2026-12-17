#include "common.h"

s32 func_800E4BA4_ovl1();
s32 func_800E4BC8_ovl1();
s32 func_800E52EC_ovl1(s32);
s32 osPfsInitPak(s32, s32 *, s32);
extern s32 D_800F6138;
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
