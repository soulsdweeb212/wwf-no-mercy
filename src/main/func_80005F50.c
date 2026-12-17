#include "common.h"

extern s16 D_80063550;
extern s16 D_80063552;

/* func_80005F50 - name: bitsPut(buf, val, n, flag)
 *
 * Appends the low n bits of val to buf (flag 0: starts again at the first bit). Returns the bytes used.
 *
 * Worth knowing:
 *   - Its C has an unused second parameter: val, 64 bits, travels in a2 and a3 on the N64.
 */
#ifdef TARGET_PC
/* PC: no unused second parameter. On the N64 a 64-bit argument starts at an even register, so val travels in a2 and
 * a3 and the C fills a1 with a parameter of its own; the callers pass (buf, val, n, flag). On the PC that filler would
 * move val and the rest by one. */
int func_80005F50(u8 *buf, u64 val, int n, int flag) {
    s16 room;
    s16 i;
    u64 mask;
    if (flag == 0) {
        D_80063550 = 0;
        D_80063552 = 0;
        return 0;
    }
    while (n > 0) {
        room = 8 - (u16)D_80063552;
        if (n + D_80063552 < 9) {
            buf[D_80063550] |= val << (room - n);
            D_80063552 = (u16)D_80063552 + n;
            n = 0;
        } else {
            buf[D_80063550] |= val >> (n - room);
            n -= room;
            D_80063552 = (u16)D_80063552 + room;
            mask = 0;
            for (i = 0; i < n; i++) mask = (mask << 1) | 1;
            val &= mask;
        }
        if (D_80063552 >= 8) {
            D_80063552 = D_80063552 - 8;
            D_80063550 = (u16)D_80063550 + 1;
        }
    }
    if (D_80063552 == 0) return D_80063550;
    return D_80063550 + 1;
}
#else
int func_80005F50(u8 *buf, int unused, u64 val, int n, int flag) {
    s16 room;
    s16 i;
    u64 mask;
    if (flag == 0) {
        D_80063550 = 0;
        D_80063552 = 0;
        return 0;
    }
    while (n > 0) {
        room = 8 - (u16)D_80063552;
        if (n + D_80063552 < 9) {
            buf[D_80063550] |= val << (room - n);
            D_80063552 = (u16)D_80063552 + n;
            n = 0;
        } else {
            buf[D_80063550] |= val >> (n - room);
            n -= room;
            D_80063552 = (u16)D_80063552 + room;
            mask = 0;
            for (i = 0; i < n; i++) mask = (mask << 1) | 1;
            val &= mask;
        }
        if (D_80063552 >= 8) {
            D_80063552 = D_80063552 - 8;
            D_80063550 = (u16)D_80063550 + 1;
        }
    }
    if (D_80063552 == 0) return D_80063550;
    return D_80063550 + 1;
}
#endif
