#include "common.h"

typedef struct {
    u8 pad0[0x4C];
    s32 unk4C;
    s32 unk50;
} Pak;
s32 func_80036600(void *, void *, s32);
void bzero(void *, s32);
s32 func_80038DD0(Pak *, u8 *);
s32 func_80038EF0(Pak *, s32);
s32 func_80039010(Pak *, s32, u16, void *, s32);

s32 func_80039430(Pak *pak, u8 *arg1) {
    u8 buf[3][4][32];
    u8 flag[3][4];
    s32 ret;
    s32 cur;
    s32 prev;
    u16 i;
    u16 off;
    u16 addr;
    u16 prevAddr;

    cur = 1;
    prev = 0;
    prevAddr = 0;
    ret = func_80038DD0(pak, arg1);
    if (ret == 0xD) {
        ret = func_80038DD0(pak, arg1);
        if (ret == 0xD) {
            return 4;
        }
    }
    if (ret != 0) {
        return ret;
    }
    if (!(*arg1 & 1)) {
        ret = func_80038EF0(pak, 1);
        if (ret != 0) {
            return ret;
        }
    }
    bzero(flag, sizeof(flag));
    for (addr = 0x80; addr <= 0x4000; addr <<= 1) {
        i = 0;
        off = 0;
        do {
            ret = func_80039010(pak, 0, addr + off, buf[cur][i], 0x20);
            if (ret != 0) {
                return ret;
            }
            flag[cur][i] = 1;
            if (flag[prev][i] == 0) {
                ret = func_80039010(pak, 0, prevAddr + off, buf[prev][i], 0x20);
                if (ret != 0) {
                    return ret;
                }
                flag[prev][i] = 1;
            }
            if (func_80036600(buf[cur][i], buf[prev][i], 0x20) != 0) {
                i = 0;
                break;
            }
            off += 0x20;
        } while (i++ < 3);
        if (i != 0) {
            return 4;
        }
        if (prev != 0) {
            i = 0;
            off = 0;
            do {
                if (flag[cur][i] == 0) {
                    ret = func_80039010(pak, 0, addr + off, buf[cur][i], 0x20);
                    if (ret != 0) {
                        return ret;
                    }
                    flag[cur][i] = 1;
                }
                if (flag[0][i] == 0) {
                    ret = func_80039010(pak, 0, off, buf[0][i], 0x20);
                    if (ret != 0) {
                        return ret;
                    }
                    flag[0][i] = 1;
                }
                if (func_80036600(buf[cur][i], buf[0][i], 0x20) != 0) {
                    i = 0;
                    break;
                }
                off += 0x20;
            } while (i++ < 3);
        }
        if (i != 0) {
            return 4;
        }
        if (prev != 0) {
            bzero(flag[prev], 4);
        }
        prevAddr = addr;
        prev = cur;
        cur = prev ^ 3;
    }
    if (pak->unk50 >= 2 || pak->unk4C == 2) {
        i = 0;
        off = 0;
        do {
            ret = func_80039010(pak, 0, off + 0xA000, buf[cur][i], 0x20);
            if (ret != 0) {
                return ret;
            }
            ret = func_80039010(pak, 0, off + 0x2000, buf[prev][i], 0x20);
            if (ret != 0) {
                return ret;
            }
            if (func_80036600(buf[cur][i], buf[prev][i], 0x20) != 0) {
                i = 0;
                break;
            }
            off += 0x20;
        } while (i++ < 3);
        if (i != 0) {
            return 4;
        }
    }
    ret = func_80038DD0(pak, arg1);
    if (ret == 0xD) {
        ret = 4;
    }
    return ret;
}
