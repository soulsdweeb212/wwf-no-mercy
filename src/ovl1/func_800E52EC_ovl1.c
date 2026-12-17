#include "common.h"

s32 func_800399D4(s32, u8 *, s32);
extern s32 D_800F6138;

/* func_800E52EC_ovl1 - name: pakCheckRumble(channel)
 *
 * Tries to start a Rumble Pak in port channel (osMotorInit). Returns 0x40 when there is one, else the libultra error.
 */
s32 func_800E52EC_ovl1(s32 arg0) {
    u8 buf[0x68];
    s32 ret = func_800399D4(D_800F6138, buf, arg0);

    if (ret == 0) {
        return 0x40;
    }
    return ret;
}
