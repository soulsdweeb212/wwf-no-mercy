#include "common.h"

extern u8 D_800A9478[];
void bcopy(void *, void *, s32);

void func_8010B4A0_ovl3(s32 i, s32 j) {
    u8 t[0xC];
    u8 *p = D_800A9478 + 0x104;
    u8 *a;
    u8 *b;
    s32 x;
    s32 y;

    if (*(s32 *)p & 2) {
        u8 *q;

        x = i * 0x18;
        q = p + 0x24;
        a = x + q;
        y = j * 0x18;
        b = y + q;
        bcopy(a, t, 0xC);
        bcopy(b, a, 0xC);
        bcopy(t, b, 0xC);
        {
            u8 *r = p + 0x30;

            a = x + r;
            b = y + r;
        }
    } else {
        s32 k = i * 0xC;
        u8 *q = p + 0x24;

        a = k + q;
        b = j * 0xC + q;
    }
    bcopy(a, t, 0xC);
    bcopy(b, a, 0xC);
    bcopy(t, b, 0xC);
}
