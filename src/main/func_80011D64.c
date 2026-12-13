#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
extern s32 func_800007D4(s32);
#endif
extern void func_80011B68(void);
extern void func_80036B60(void *, void *, s32);
extern u8 D_80069F20[];
extern u8 D_80069F21[];
extern u8 D_80069F22[];
extern u8 D_80069F23[];
extern u8 D_80069F24[];
extern u8 D_80069F26[];
extern u8 D_80069F28[];
extern u8 D_80069F2C[];
extern u8 D_80069F78[];
extern s8 D_8006A228[];
extern u8 D_8006A248[];
extern u8 D_8006A268[];
extern s16 D_8009EDD4;
extern s8 D_800A98C0;

void func_80011D64(void) {
    u32 i;
    s32 off;
    u8 *s2;
    u8 *s1;
    u8 *s3;
    s8 *s5;
    u8 *v1;
    s8 *a0;
    u8 *base;
    s32 one;
    s32 neg;

    func_80011B68();
    i = 0;
    one = 1;
    neg = -1;
    s3 = D_8006A248;
    s5 = D_8006A228;
    base = D_80069F78;
    s2 = base + 0x60;
    s1 = base;
    off = 0;
    do {
        *(s32 *)(D_80069F28 + off) = func_800007D4(0x80);
        *(s32 *)(D_80069F2C + off) = func_800007D4(0x80);
        *(D_80069F20 + off) = one;
        *(D_80069F21 + off) = 0;
        *(s16 *)(D_80069F24 + off) = neg;
        *(s16 *)(D_80069F26 + off) = neg;
        func_80036B60(s1, s2, 1);
        func_80036B60(s1 + 0x18, s2 + 4, 1);
        v1 = s3 + 1;
        a0 = s5 + 1;
        *(D_80069F22 + off) = 0;
        *(D_80069F23 + off) = 0;
        do {
            *a0 = neg;
            *v1 = 0;
            v1++;
            a0++;
        } while (v1 < s3 + 8);
        D_8006A268[i] = one;
        s3 += 8;
        s5 += 8;
        s2 += 0xC0;
        s1 += 0xC0;
        i++;
        off += 0xC0;
    } while (i < 4);
    D_8009EDD4 = 1;
    D_800A98C0 = 0;
}
