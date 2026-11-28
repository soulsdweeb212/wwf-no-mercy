#include "common.h"

s32 __osContRamRead(s32, s32, u16, u8 *);
s32 __osContRamWrite(s32, s32, u16, u8 *, s32);
s32 func_8003E720(u8 *, u8);

s32 func_80039010(u8 *pfs, u16 flag, u16 address, u8 *buffer, u16 size)
{
    s32 ret;
    s32 i;
    u8 bank;

    bank = address >> 14;
    if (bank != pfs[0x64]) {
        ret = func_8003E720(pfs, bank);
        if (ret != 0) return ret;
    }
    if (size == 0) return 0;
    size >>= 5;
    address = (address | 0xC000) >> 5;
    if (flag == 1) {
        for (i = 0; i < size; i++, buffer += 0x20) {
            ret = __osContRamWrite(*(s32 *)(pfs + 4), *(s32 *)(pfs + 8), address, buffer, 0);
            if (ret != 0) break;
            if (++address >= 0x800 && i < size - 1) {
                ret = func_8003E720(pfs, ++bank);
                if (ret != 0) break;
                address = 0x600;
            }
        }
    } else {
        for (i = 0; i < size; i++, buffer += 0x20) {
            ret = __osContRamRead(*(s32 *)(pfs + 4), *(s32 *)(pfs + 8), address, buffer);
            if (ret != 0) break;
            if (++address >= 0x800 && i < size - 1) {
                ret = func_8003E720(pfs, ++bank);
                if (ret != 0) break;
                address = 0x600;
            }
        }
    }
    if (ret == 2) ret = 4;
    return ret;
}
