#include "common.h"

s32 func_800FD128(void *);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern u8 *D_8015A6F0;
extern u8 *D_8016B8E8;
extern u8 *D_8016B92C;
#define F(p, t, o) (*(t *)((p) + (o)))

s32 func_800FB4C0(u8 *arg0) {
    s32 s0;
    s32 v1;
    s32 t;

    if (!(F(arg0, u16, 0x82) & 1)) return 0;
    if (!(F(arg0, u8, 0xE9) & 0x10)) return 0;
    if (!(D_80097EC0 & 0x2000)) return 0;
    if (D_800A9950 & 0x40) return 0;
    if (F(D_8016B92C, u8, 0xF2) & 0x18) {
        s0 = 0;
        if (func_8012E0DC(F(D_8016B8E8, s16, 0xDE) - F(arg0, s16, 0xAA)) >= 0x33) {
            s0 = func_8012E040(0x12C) != 0;
        } else if (F(D_8016B8E8, s16, 0xDC) >= 0xA8D && F(D_8016B92C, s16, 0xA0) != -1 && (F(D_8016B92C, u16, 0x82) & 2) && func_8012E040(0x12C) != 0) {
            s0 = 1;
        }
        if (F(D_8015A6F0, s16, 0x3E) >= 0x5A) return 0;
        v1 = F(D_8015A6F0, s32, 0x48);
        if (v1 < 0xF) goto skip;
        if (v1 < 0x11) goto call;
        if (v1 != 0x13) goto skip;
call:
        if (func_8012E040(0x1F4) != 0) return 0;
skip:
        t = func_800FD128(D_8016B92C) & 2;
        if (F(D_8016B92C, u16, 0x9E) & 2) {
            if (t) return 0;
        } else {
            if (!t) return 0;
        }
        if (s0) return 1;
    }
    return 0;
}
