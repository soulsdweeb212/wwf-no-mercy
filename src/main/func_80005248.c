#include "common.h"

extern u8 D_80063270[];
extern s32 D_80063328;
extern u8 D_8006332C;
s32 func_80005034(s32);
void func_8000512C(void);
s32 func_8000516C(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800051A8 and func_80039010 (libultra's osGbpakReadWrite) */
s32 func_800051A8(void);
#endif
s32 func_80038DD0(u8 *, u8 *);
#ifndef TARGET_PC /* on PC, see above */
s32 func_80039010(u8 *, s32, s32, s32, s32);
#endif

/* func_80005248 - name: gbPakRead(channel, buffer, address, size)
 *
 * Reads size bytes of the Game Boy cartridge in the Transfer Pak of controller port `channel` (0 to 3), from
 * cartridge address `address`, into buffer. address and size must be multiples of 0x20 and stay below 0xC000
 * (func_8000516C). Opens the pak (func_80005034), selects the cartridge's RAM (func_800051A8), reads
 * (osGbpakReadWrite) and checks the pak's status (osGbpakGetStatus), then frees the bus and waits a moment. Returns 0
 * when it worked; 0x80 for bad arguments; func_80005034's bits; 8 when a libultra call failed; 0x10 when the status's
 * bit 0 is clear (inferred: the cartridge was pulled out).
 */
#ifdef TARGET_PC
/* PC: the buffer is an address, an s32 on the N64. func_800051A8 returns its result here (port_decls.h); on the N64
 * it is void and leaves that result in v0. */
s32 func_80005248(s32 channel, u8 *buffer, s32 address, s32 size) {
    s32 ret = 0;
    s32 i;

    if (buffer != NULL && channel >= 0 && channel < 4 && func_8000516C(address, size) == 1) {
        ret = func_80005034(channel);
        if (ret == 0) {
            D_80063328 = func_800051A8();
            if (D_80063328 == 0) {
                D_80063328 = func_80039010(D_80063270, 0, address & 0xFFFF, buffer, size & 0xFFFF);
            }
            if (D_80063328 == 0) {
                D_80063328 = func_80038DD0(D_80063270, &D_8006332C);
            }
            if (D_80063328 != 0) {
                ret |= 8;
            } else if (!(D_8006332C & 1)) {
                ret = 0x10;
            }
        }
        func_8000512C();
        /* a wait that the N64 spends counting to size */
        for (i = 0; i < size; i++) {
        }
    } else {
        ret |= 0x80;
    }
    return ret;
}
#else
s32 func_80005248(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret = 0;
    s32 i;

    if ((arg1 != 0 & arg0 >= 0) && arg0 < 4 && func_8000516C(arg2, arg3) == 1) {
        ret = func_80005034(arg0);
        if (ret == 0) {
            if ((D_80063328 = func_800051A8()) != 0 ||
                (D_80063328 = func_80039010(D_80063270, 0, arg2 & 0xFFFF, arg1, arg3 & 0xFFFF)) != 0 ||
                (D_80063328 = func_80038DD0(D_80063270, &D_8006332C)) != 0 ||
                !(D_8006332C & 1)) {
                if (D_80063328 != 0) {
                    ret |= 8;
                } else {
                    ret = 0x10;
                }
            }
        }
        func_8000512C();
        for (i = 0; i < arg3; i++) ;
    } else {
        ret |= 0x80;
    }
    return ret;
}
#endif
