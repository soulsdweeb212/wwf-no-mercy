#include "common.h"

extern s32 D_80097EC0;
extern s32 D_800A9950;

s32 func_800ED954(u8 *arg0) {
    u32 t;
    u32 m;
    u16 n;
    s32 r;
    if ((D_80097EC0 & 0x4000) && (D_800A9950 & 0x400) && (arg0[0xE9] & 0x10) && (*(u16 *)(arg0 + 0x82) & 4)) {
        r = 0;
    } else {
        t = *(u16 *)(arg0 + 0x94);
        m = t & 0x41;
        r = 1;
        if (m) {
            n = (t | m) & 2;
            r = n != 0;
        }
    }
    return r;
}
