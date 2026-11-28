#include "common.h"

extern s32 D_80053460;
extern u8 D_8008E6E0[];
extern u8 D_800A4020[];
extern u8 D_800A8448[];
extern s32 D_800A8454;
s32 func_80036B60(void *, void *, s32);
s32 func_80036CD0(void *, void *, s32);
s32 func_80036E00(void *, s32, s32);
s32 func_8002FA50(s32, s32, s32, u8 *);
s32 func_8002FC40(s32, s32, u8 *);
s32 func_8002EDA0(void *, void *, s32);
s32 func_8003D530(void *, s32, s32);

typedef struct { s32 a; s32 b; s32 c; s8 d; } S590;
typedef struct { u8 pad[2]; s8 f2; u8 pad2; s32 f4; s32 f8; s32 fC; s32 f10; } S370;

void __osPiGetAccess(void) {
    s32 sp10;

    if (D_80053460 == 0) {
        D_80053460 = 1;
        func_80036B60((void *)0x800A4020, D_8008E6E0, 1);
        func_80036E00((void *)0x800A4020, 0, 0);
    }
    func_80036CD0((void *)0x800A4020, &sp10, 1);
}

s32 func_8002F590(S590 *arg0, u8 *arg1) {
    u8 sp10[2];
    s32 v;

    v = func_8002FC40(arg0->a, arg0->b, arg1);
    if (v != 0) return v;
    if (*arg1 & 1) return 0xF;
    v = func_8002FA50(arg0->a, arg0->b, 0, sp10);
    if (v != 0) return v;
    arg0->d = sp10[0] & 7;
    if (sp10[0] & 0x40) return 0xF;
    return sp10[1] << 8;
}

s32 func_8002F9D0(u8 *arg0, u32 n) {
    u32 crc = 0, mask, b;

    for (; n; n--, arg0++) {
        mask = 0x80;
        b = *arg0;
        for (; mask; mask >>= 1) {
            crc <<= 1;
            if (b & mask) {
                if (crc & 0x100) crc ^= 0x84;
                else crc++;
            } else if (crc & 0x100) crc ^= 0x85;
        }
    }
    do {
        crc <<= 1;
        if (crc & 0x100) crc ^= 0x85;
        n++;
    } while (n < 8);
    return crc & 255;
}

void func_80030370(S370 *arg0, s8 arg1, s32 arg2, s32 arg3) {
    func_8003D530(D_800A8448, D_800A8454 | 0x10000, 0xB4000000);
    arg0->f2 = arg1;
    arg0->f4 = arg3;
    arg0->f8 = arg2;
    arg0->fC = 0;
    arg0->f10 = 0x80;
    func_8002EDA0(D_800A8448, arg0, 1);
}
