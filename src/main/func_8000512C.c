#include "common.h"

s32 func_80005C28();
s32 func_80038EF0(s32 *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8004365C, the address of the controllers' queue (s32 *) */
extern s32 D_8004365C;
#endif
extern s32 D_80063270;

/* func_8000512C - name: gbPakClose()
 *
 * Closes the Transfer Pak (the Game Boy pak) that gbPakOpen (func_80005034) opened: when it holds the controllers'
 * bus (D_8004365C, the queue's address that func_80005BE4 returned), turns the pak's power off (func_80038EF0 with
 * 0), frees the bus (func_80005C28) and clears D_8004365C.
 *
 * Worth knowing:
 *   - func_80038EF0 writes 32 bytes of its second argument to the pak's block 0x580 and, for a value other than 0,
 *     waits a while after; that it is libultra's osGbpakPower is inferred.
 */
void func_8000512C(void) {
    if (D_8004365C != 0) {
        func_80038EF0(&D_80063270, 0);
        func_80005C28();
        D_8004365C = 0;
    }
}
