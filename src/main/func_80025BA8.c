#include "common.h"

extern u8 D_80052D18[];
extern u16 D_8009FDEA;
extern s32 D_80084E54;
extern u8 D_80085510[];
extern u8 D_80088FF8[];
extern s32 D_8008902C;
extern u8 D_80088F11[][2];
struct W { u8 pad[0x14]; u32 *p; u8 pad2[0xC4]; };
extern struct W D_80088748[];
u8 func_800D9AB0(s32, s16, s32);
void func_800105B4(void *, s32, s32);

s32 func_80025C48(s32 a) {
    s32 i;
    for (i = 0; i < 12; i++) {
        if (a == D_80052D18[i]) {
            return (D_8009FDEA & (1 << i)) == 0;
        }
    }
    return 1;
}

void func_80025BA8(void) {
    s32 n = 0;
    s32 i;
    D_8009FDEA = 0;
    for (i = 0; i < 0x1F; i++) {
        u8 r = func_800D9AB0(5, i, 0);
        if (r != 2) {
            if (r == 0) {
                D_8009FDEA |= 1 << n;
            }
            n++;
        }
    }
}

void func_80025B4C(void) {
    func_800105B4(D_80085510, D_80084E54, 4);
    D_80084E54 = 0;
    func_800105B4(D_80088FF8, D_8008902C, 1);
    D_8008902C = 0;
}

void func_80025EA4(s16 a, s16 b) {
    if (b != (s8)D_80088F11[a][0]) {
        if (b != -1) {
            *D_80088748[a].p &= ~0x80;
        } else {
            *D_80088748[a].p |= 0x80;
        }
        D_80088F11[a][0] = b;
    }
}
