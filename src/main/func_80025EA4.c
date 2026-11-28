#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
extern u8 D_80088F11[][2];
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
extern struct W D_80088748[];

s32 func_80025C48(s32 a);

void func_80025EA4(s16 a, s16 b) {
    s16 v = b;
    if (b != (s8)D_80088F11[a][0]) {
        struct W *w = &D_80088748[a];
        if (b != -1) {
            *w->p &= ~0x80;
        } else {
            v = -1;
            *w->p |= 0x80;
        }
        D_80088F11[a][0] = v;
    }
}
