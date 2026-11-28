#include "common.h"

extern u8 D_80159990[];
extern s32 D_80097EC0;
extern s32 D_800A9950;
s32 func_800EBBF4();

s32 func_800ED8F8(s32 a) {
    return *(s32 *)(D_80159990 + a * 0x358 + 8);
}

s32 func_800ED924(u8 *arg0) {
    if (*(u16 *)(arg0 + 0x8A) & 0x800) {
        func_800EBBF4(arg0 + 0xFC);
        return 1;
    }
    return 0;
}

s32 func_800ED954(u8 *arg0) {
    u16 t;
    s32 r;
    if ((D_80097EC0 & 0x4000) && (D_800A9950 & 0x400) && (arg0[0xE9] & 0x10) && (*(u16 *)(arg0 + 0x82) & 4)) {
        r = 0;
    } else {
        t = *(u16 *)(arg0 + 0x94);
        r = 1;
        if (t & 0x41) {
            r = (t & 2) ? 1 : 0;
        }
    }
    return r;
}

s32 func_800ED844(s32 a) {
    u8 *e = D_80159990 + a * 0x358;
    s32 r = 0;
    switch (*(s32 *)(e + 0x14)) {
    case 0x64:
        r = 4;
        break;
    case 0x55:
        if (*(s32 *)(e + 0x78) & 4) r = 1;
        break;
    case 0x4A:
        r = 2;
        break;
    case 7:
        if (*(u16 *)(e + 0x8C) & 0x10) r = 0x10;
        break;
    }
    return r;
}
