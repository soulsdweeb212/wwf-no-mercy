#include "common.h"

s32 __osContRamRead(s32, s32, u16, u8 *);
u8 *func_800007D4(s32);
void func_8000093C(u8 *);
void osInvalDCache(void *, s32);
extern s32 D_800F6138;

void func_800E4C68_ovl1(void) {
    u8 *buf = func_800007D4(0x100);
    u8 *p;
    s32 i;

    osInvalDCache(buf, 0x100);
    for (i = 0, p = buf; i < 8; i++, p += 0x20) {
        __osContRamRead(D_800F6138, 0, i, p);
    }
    func_8000093C(buf);
}
