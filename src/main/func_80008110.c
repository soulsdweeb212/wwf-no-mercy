#include "common.h"

extern u8 D_80067C60[];
typedef struct { u8 pad[0x50]; s32 a; s32 b; } E58;
extern E58 *D_8009EDD8;
s32 func_80007E40(u8 c, s32 unused);

u8 *func_80007E7C(u8 *dst, u8 *src, s32 n) {
    s32 i = 0;
    u8 *t = D_80067C60;
    s32 idx;
    n &= 0xff;
    if (n > 0) {
        do {
            idx = func_80007E40(*src, 0) * 2;
            dst[0] = t[idx];
            dst[1] = t[idx + 1];
            src++;
            dst += 2;
            if (*src == 0) break;
            i++;
        } while (i < n);
    }
    *dst = 0;
    return dst;
}

E58 *func_80008110(s32 a, s32 b) {
    E58 *p = D_8009EDD8;
    s32 i = 0;
    for (; i < 40; i++, p++) {
        if (p->a == a && p->b == b) return p;
    }
    i = 0;
    p = D_8009EDD8;
    for (; i < 40; i++, p++) {
        if (p->a == 0) return p;
    }
    return 0;
}

void func_800082A8(u32 val, s32 bits, u8 *buf, s32 *pos) {
    s32 q = *pos;
    u32 v = (val & ((1 << bits) - 1)) << (q & 7);
    buf += q / 8;
    if (v & 0xFF) buf[0] |= v;
    if (v & 0xFF00) buf[1] |= v >> 8;
    if (v & 0xFF0000) buf[2] |= v >> 16;
    if (v & 0xFF000000) buf[3] |= v >> 24;
    *pos += bits;
}
