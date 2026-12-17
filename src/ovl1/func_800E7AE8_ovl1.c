#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80008350 */
s32 func_80008350(u8, s32, s32 *);
#endif
extern u8 D_800F6390[];

/* func_800E7AE8_ovl1 - name: packedValue36(packed, index)
 *
 * Value index of packValues36's bit stream. 0 for an index of 0x36 or more.
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). */
s32 func_800E7AE8_ovl1(u8 *packed, s32 index) {
    s32 bitPos = 0;
    s32 i;

    for (i = 0; i < 0x36; i++) {
        if (i == index) {
            return func_80008350(D_800F6390[i], packed, &bitPos);
        }
        bitPos += D_800F6390[i];
    }
    return 0;
}
#else
s32 func_800E7AE8_ovl1(s32 arg0, s32 arg1) {
    s32 sp10 = 0;
    s32 i;

    for (i = 0; i < 0x36; i++) {
        if (i == arg1) {
            return func_80008350(D_800F6390[i], arg0, &sp10);
        }
        sp10 += D_800F6390[i];
    }
    return 0;
}
#endif
