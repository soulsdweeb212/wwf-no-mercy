#include "common.h"

s32 __osContRamRead(s32, s32, u16, u8 *);
s32 __osContRamWrite(s32, s32, u16, u8 *, s32);
u8 *func_800007D4(s32);
void func_8000093C(u8 *);
void func_80034440(void *, s32);
void osInvalDCache(void *, s32);
extern s32 D_800F6138;

/* func_800E4CE8_ovl1 - name: pakBumpBlocks()
 *
 * Reads the first 8 blocks of the Controller Pak in port 0, adds one to every byte and writes them back
 * (__osContRamWrite) (inferred: a test, as func_800E4C68_ovl1).
 */
void func_800E4CE8_ovl1(void) {
    u8 *buf = func_800007D4(0x100);
    u8 *p;
    s32 i;

    osInvalDCache(buf, 0x100);
    for (i = 0, p = buf; i < 8; i++, p += 0x20) {
        __osContRamRead(D_800F6138, 0, i, p);
    }
    for (i = 0; i < 0x100; i++) {
        buf[i]++;
    }
    func_80034440(buf, 0x100);
    for (i = 0, p = buf; i < 8; i++, p += 0x20) {
        __osContRamWrite(D_800F6138, 0, i, p, 1);
    }
    func_8000093C(buf);
}
