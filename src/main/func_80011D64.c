#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800007D4 */
extern s32 func_800007D4(s32);
#endif
extern void func_80011B68(void);
extern void func_80036B60(void *, void *, s32);
#ifndef TARGET_PC /* the PC names the fields of port_decls.h's AnimChannel, and declares the rest below */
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
#endif
extern s16 D_8009EDD4;
extern s8 D_800A98C0;

#ifdef TARGET_PC
/* PC: the same settings on port_decls.h's AnimChannel, whose buffers are addresses. The N64 code steps through the
 * four records of 0xC0 bytes by offsets from the names of their fields. */
extern s8 D_8006A228[4][8];
extern u8 D_8006A248[4][8];
extern u8 D_8006A268[];

void func_80011D64(void) {
    AnimChannel *c;
    s32 i;
    s32 j;

    func_80011B68();
    for (i = 0; i < 4; i++) {
        c = &D_80069F20[i];
        c->buf[0] = func_800007D4(0x80);
        c->buf[1] = func_800007D4(0x80);
        c->unk0 = 1;
        c->unk1 = 0;
        c->anim = -1;
        c->frame = -1;
        func_80036B60(c->mq[0], &c->msg[0], 1);
        func_80036B60(c->mq[1], &c->msg[1], 1);
        c->cur = 0;
        c->busy = 0;
        for (j = 1; j < 8; j++) {
            D_8006A228[i][j] = -1;
            D_8006A248[i][j] = 0;
        }
        D_8006A268[i] = 1;
    }
    D_8009EDD4 = 1;
    D_800A98C0 = 0;
}
#else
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
#endif
