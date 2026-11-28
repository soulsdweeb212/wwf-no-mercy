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

void __osPiGetAccess(void);

s32 func_8002F590(S590 *arg0, u8 *arg1);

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

