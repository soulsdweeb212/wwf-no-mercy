#include "common.h"

extern u8 D_8007EC60[];
extern s16 *D_8004FC48[];
extern s8 D_8004FD94[];

void func_8001F1F0(s32 arg0) {
    u8 *b = D_8007EC60 + arg0 * 0x44C;
    s32 i = arg0 * 5;
    s32 end;
    u8 *p;
    arg0 += 1;
    end = arg0 * 5;
    if (i < end) {
        p = b + 0x18;
        do {
            i += 1;
            *p &= 0x7F;
            p += 0xDC;
        } while (i < end);
    }
}

void func_8001F264(s32 arg0) {
    u8 *b = D_8007EC60 + arg0 * 0x44C;
    s32 i = arg0 * 5;
    s32 end;
    u8 *p;
    arg0 += 1;
    end = arg0 * 5;
    if (i < end) {
        p = b + 0x18;
        do {
            i += 1;
            *p |= 0x80;
            p += 0xDC;
        } while (i < end);
    }
}

void func_80018888(u8 *arg0, s8 *arg1) {
    s8 *c = D_8004FD94;
    s16 *dst = (s16 *)(arg0 + 0x1E0);
    s16 *src = D_8004FC48[arg1[0x33]];
    if (dst != 0) {
        if (src != 0) {
            if (*c != 0) {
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
    }
}
