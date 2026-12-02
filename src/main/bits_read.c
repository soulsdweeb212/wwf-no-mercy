#include "common.h"

/* Originally func_80006154 (its address name in decompdecomp's split assembly); the name bits_read comes from decompdecomp's symbol list. */

extern s16 D_80063554;
extern s16 D_80063556;

u64 bits_read(u8 *buf, int n, int flag) {
    u64 res;
    s16 room;
    s16 i;
    if (flag == 0) {
        D_80063554 = 0;
        D_80063556 = 0;
        return 0;
    }
    res = 0;
    while (n > 0) {
        room = 8 - (u16)D_80063556;
        if (D_80063556 + n < 9) {
            u64 val;
            u64 mask;
            res <<= n;
            val = buf[D_80063554] >> (room - n);
            mask = 0;
            for (i = 0; i < n; i++) {
                mask <<= 1;
                mask |= 1;
            }
            res |= val & mask;
            D_80063556 = (u16)D_80063556 + n;
            n = 0;
        } else {
            u64 val;
            u64 mask;
            res <<= room;
            val = buf[D_80063554];
            mask = 0;
            for (i = 0; i < room; i++) {
                mask <<= 1;
                mask |= 1;
            }
            res |= val & mask;
            n -= room;
            D_80063556 = (u16)D_80063556 + room;
        }
        if (D_80063556 >= 8) {
            D_80063556 -= 8;
            D_80063554 = (u16)D_80063554 + 1;
        }
    }
    return res;
}
