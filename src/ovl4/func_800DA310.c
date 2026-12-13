#include "common.h"

#ifndef TARGET_PC /* on PC, port.h defines Gfx */
typedef struct { u32 w0, w1; } Gfx;
#endif
extern s8 D_80144720[];
extern s8 D_80144727;

s32 func_800DA310(Gfx **arg0, s16 arg1) {
    s32 ret = 0;
    Gfx *gfx = *arg0;
    s32 i;
    Gfx *p0, *p1, *p2, *p3, *p4, *p5, *p6, *p7, *p8, *p9, *p10, *p11;

    p0 = gfx++;
    p1 = gfx++;
    p2 = gfx++;
    p0->w0 = 0xFA000000;
    p0->w1 = 0x80;
    p3 = gfx++;
    p1->w0 = 0xE200001C;
    p1->w1 = 0x504240;
    p2->w0 = 0xFCFFFFFF;
    p2->w1 = 0xFFFDF6FB;
    p3->w0 = 0xE3000A01;
    p3->w1 = 0;
    i = D_80144727;
    p4 = gfx++;
    p4->w0 = 0xF63C01E0;
    p4->w1 = 0x26C000 | (((0x73 - D_80144720[i]) & 0x3FF) << 2);
    p5 = gfx++;
    p5->w0 = 0xF65141E0;
    p5->w1 = 0x3C0000 | (((0x73 - D_80144720[i]) & 0x3FF) << 2);
    p6 = gfx++;
    p6->w0 = 0xF63C0000 | (((D_80144720[i] + 0x7D) & 0x3FF) << 2);
    p6->w1 = 0x26C1E0;
    p7 = gfx++;
    p7->w0 = 0xF6514000 | (((D_80144720[i] + 0x7D) & 0x3FF) << 2);
    p7->w1 = 0x3C01E0;
    p8 = gfx++;
    p8->w0 = 0xF6000320 | (((D_80144720[i] * 3 + 0xF0) & 0x3FF) << 14);
    p8->w1 = (((0xF0 - D_80144720[i] * 3) & 0x3FF) << 14) | 0x2DC;
    p9 = gfx++;
    p9->w0 = 0xF60000E8 | (((D_80144720[i] * 2 + 0xF0) & 0x3FF) << 14);
    p9->w1 = (((0xF0 - D_80144720[i] * 2) & 0x3FF) << 14) | 0xA4;
    p10 = gfx++;
    p11 = gfx++;
    p10->w0 = 0xE7000000;
    p10->w1 = 0;
    p11->w0 = 0xE200001C;
    p11->w1 = 0x0F0A7008;
    *arg0 = gfx;
    if (arg1 == 1) {
        if (++D_80144727 >= 7) {
            D_80144727 = 6;
            ret = 1;
        }
    } else {
        if (--D_80144727 < 0) {
            D_80144727 = 0;
            ret = 1;
        }
    }
    return ret;
}
