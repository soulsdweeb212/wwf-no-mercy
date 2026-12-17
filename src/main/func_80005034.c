#include "common.h"

extern s32 func_80004FE0();
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80005BE4 */
extern s32 func_80005BE4();
#endif
extern void func_80005C28();
#ifdef TARGET_PC
/* PC: libultra's osGbpakInit(queue, pfs, channel), which the port replaces (pc_rules.md 3.15). */
s32 func_80038BD0(void *queue, void *pfs, s32 channel);
#else
extern s32 func_80038BD0(s32, void *, s32);
#endif
extern s32 func_800391F0(void *, void *, void *);
extern s32 func_80039430(void *, void *);
#ifdef TARGET_PC
/* PC: D_8004365C holds the address that func_80005BE4 returns, an s32 on the N64. */
extern s32 *D_8004365C;
#else
extern s32 D_8004365C;
#endif
extern char D_80063270[];
extern char D_800632D8[];
extern s32 D_80063328;
extern char D_8006332C[];

/* func_80005034 - name: gbPakOpen(channel)
 *
 * Opens the Transfer Pak (the Game Boy pak) in controller port `channel`: takes the controllers' bus once
 * (func_80005BE4, kept in D_8004365C), starts the pak (osGbpakInit), reads the cartridge's header (osGbpakReadId) and,
 * when it is the right cartridge (func_80004FE0), checks its connection (osGbpakCheckConnector). Returns 0 when all
 * worked; 4 for another cartridge; with bit 0 set when a libultra call failed (its error in D_80063328). When the pak
 * does not start, it frees the bus again.
 */
s32 func_80005034(s32 arg0) {
    s32 ret = 0;
    if (D_8004365C == 0) {
        D_8004365C = func_80005BE4();
    }
    D_80063328 = func_80038BD0(D_8004365C, D_80063270, arg0);
    if (D_80063328 == 0) {
        D_80063328 = func_800391F0(D_80063270, D_800632D8, D_8006332C);
        if (D_80063328 == 0) {
            if (func_80004FE0() == 1) {
                D_80063328 = func_80039430(D_80063270, D_8006332C);
            } else {
                ret = 4;
            }
        }
    } else {
        func_80005C28();
        D_8004365C = 0;
    }
    if (D_80063328 != 0) {
        ret |= 1;
    }
    return ret;
}
