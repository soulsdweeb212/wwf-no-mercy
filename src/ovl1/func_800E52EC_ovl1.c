#include "common.h"

#ifdef TARGET_PC
/* PC: libultra's osMotorInit(queue, pfs, channel), which the port replaces (pc_rules.md 3.15). */
s32 func_800399D4(void *queue, void *pfs, s32 channel);
/* PC: D_800F6138 holds the address of the controllers' message queue (func_800E4BA4_ovl1), an s32 on the N64. */
extern s32 *D_800F6138;
#else
s32 func_800399D4(s32, u8 *, s32);
extern s32 D_800F6138;
#endif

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
