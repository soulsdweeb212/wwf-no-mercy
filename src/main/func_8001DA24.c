#include "common.h"

extern s16 D_8005084C[];
extern s32 D_8007B898;
extern u8 D_8007B8A0[];
extern s16 D_8007D798;
extern u8 D_8007EC60[];
extern s16 *D_8004FC48[];
extern s8 D_8004FD94[];
void func_800105B4(void *, s32, s16);

void func_8001DA24(void) {
    func_800105B4(D_8007B8A0, D_8007B898, D_8005084C[D_8007D798]);
    D_8007B898 = 0;
}

void func_8001F1F0(s32 arg0) {
    s32 end;
    s32 i;
    u8 *p;
    i = arg0 * 5;
    end = (arg0 + 1) * 5;
    if (i < end) {
        p = D_8007EC60 + arg0 * 0x44C + 0x18;
        do {
            i += 1;
            *p &= 0x7F;
            p += 0xDC;
        } while (i < end);
    }
}

void func_8001F264(s32 arg0) {
    s32 end;
    s32 i;
    u8 *p;
    i = arg0 * 5;
    end = (arg0 + 1) * 5;
    if (i < end) {
        p = D_8007EC60 + arg0 * 0x44C + 0x18;
        do {
            i += 1;
            *p |= 0x80;
            p += 0xDC;
        } while (i < end);
    }
}

void func_80018888(u8 *arg0, u8 *arg1) {
    s8 *c = D_8004FD94;
    s16 *dst = (s16 *)(arg0 + 0x1E0);
    s16 *src = D_8004FC48[arg1[0x33]];
    if (dst != 0 && src != 0 && *c != 0) {
        do {
            s16 v = *src;
            if (v != 0) {
                *dst = v;
            } else {
                *dst = 0;
            }
            c += 1;
            src += 1;
            dst += 2;
        } while (*c != 0);
    }
}
