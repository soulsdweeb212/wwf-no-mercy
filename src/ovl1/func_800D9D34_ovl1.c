#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares D_800BD910, the bits this file reaches as D_800BD900 + 0x10 */
extern s32 D_800BD900;
#endif

void func_800D9D34_ovl1(u32 arg0) {
    s32 byte;
    u32 n;
    u8 *ptr;

    if (arg0 < 0xAFU) {
        n = arg0;
        if ((s32) arg0 < 0) {
            n = arg0 + 7;
        }
        byte = (s32) n >> 3;
#ifdef TARGET_PC
        /* PC: the progress bits (port_decls.h). */
        ptr = &D_800BD910[byte];
#else
        ptr = byte + (((s8 *)&D_800BD900 + 0x10));
#endif
        *ptr &= ~(1 << (arg0 - (byte * 8)));
    }
}
