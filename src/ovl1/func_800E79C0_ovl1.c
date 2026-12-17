#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800082A8 and func_80008350 */
void func_800082A8(u16, u8, s32, s32 *);
u16 func_80008350(u8, s32, s32 *);
#endif
extern u8 D_800F6390[];

/* func_800E79C0_ovl1 - name: packValues36(values, packed, write)
 *
 * Packs (write not 0) or unpacks the 0x36 16-bit values at values, value i in D_800F6390[i] bits.
 */
#ifdef TARGET_PC
/* PC: the packed bytes are an address, an s32 on the N64 (port_decls.h). Value i takes D_800F6390[i] bits. */
void func_800E79C0_ovl1(u16 *values, u8 *packed, s32 write) {
    s32 bitPos;
    s32 i;
    u16 *value;

    value = values;
    bitPos = 0;
    for (i = 0; i < 0x36; i++) {
        if (write != 0) {
            func_800082A8(*value, D_800F6390[i], packed, &bitPos);
        } else {
            *value = func_80008350(D_800F6390[i], packed, &bitPos);
        }
        value++;
    }
}
#else
void func_800E79C0_ovl1(u16 *arg0, s32 arg1, s32 arg2) {
    s32 sp10;
    s32 i;
    u16 *q;

    q = arg0;
    sp10 = 0;
    for (i = 0; i < 0x36; i++) {
        if (arg2 != 0) {
            func_800082A8(*q, D_800F6390[i], arg1, &sp10);
        } else {
            *q = func_80008350(D_800F6390[i], arg1, &sp10);
        }
        q++;
    }
}
#endif
