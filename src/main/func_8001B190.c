#include "common.h"

extern u8 D_8007B098[];
extern u8 D_8007AC40[];
extern s32 D_800500B8[];
extern s32 D_800500BC[];
extern s32 D_800500C0[];
extern u8 D_8007D78C;
extern u8 D_80050890[];
extern f64 D_80055D10;
extern f64 D_80055D18;
extern f32 D_8007D780;
extern f32 D_8007D784;
extern f32 D_8007D788;
void func_80038AC0(void *, s32, s32, s32);

void func_8001B190(s32 n) {
    u32 i = 0;
    u8 *p = D_8007B098 + n * 0x294;
    do {
        i += 1;
        *p &= 0x7F;
        p += 0xDC;
    } while (i < 3U);
}

void func_8001B1D8(s32 n) {
    u32 i = 0;
    u8 *p = D_8007B098 + n * 0x294;
    do {
        i += 1;
        *p |= 0x80;
        p += 0xDC;
    } while (i < 3U);
}

void func_8001B0B8(void) {
    u8 *q;
    s32 a1, a2, a3;
    s32 off;
    s32 i;
    u8 *r;
    q = D_8007AC40;
    i = 0;
    r = D_8007AC40 + 0x18;
    off = 0;
    do {
        a1 = *(s32 *)((u8 *)D_800500B8 + off);
        a2 = *(s32 *)((u8 *)D_800500BC + off);
        a3 = *(s32 *)((u8 *)D_800500C0 + off);
        off += 0xC;
        func_80038AC0(q + 0x1C, a1, a2, a3);
        i += 1;
        q += 0xDC;
        *r &= 0x7F;
        r += 0xDC;
    } while (i < 4);
    D_8007D78C = 0;
}

void func_8001B018(s32 arg0) {
    f32 *p;
    f32 x, y;
    p = (f32 *)(D_80050890 + (((u32)(arg0 & 0xFFFF) >> 1) * 4));
    x = *p;
    D_8007D780 = x;
    y = (f32)((f64)*p * D_80055D10);
    D_8007D784 = y;
    D_8007D788 = (f32)((f64)(x - y) * D_80055D18);
}
