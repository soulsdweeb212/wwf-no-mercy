#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u32 t;
    u8 pad1[0x40 - 0x10];
    u32 t40;
    u8 pad2[0x54 - 0x44];
    u32 t54;
    f32 f58;
    f32 f5C;
    f32 f60;
    u32 scale;
    u8 pad3[0xBF - 0x68];
    u8 bBF;
    u8 bC0;
    u8 bC1;
    u8 bC2;
    u8 state;
    u8 bC4;
    u8 bC5;
    u8 bC6;
    u8 bC7;
    u8 bC8;
    u8 padC9[4];
    u8 bCD;
} S80028B6C;

void func_80028B6C(S80028B6C *a) {
    u32 v;
    s32 w;

    if ((s32)(a->t54 - a->t) < 0 && a->state < 4) {
        a->state = 4;
        a->bC5 = 1;
        a->bCD = a->bC4;
    }
    a->bC5 = a->bBF;
    switch (a->state) {
    case 1:
        v = (((a->t - a->t40) >> 8) * a->scale) >> 10;
        if ((s32)v < a->bC6) {
            a->bC4 = a->bC0 + (s32)(a->f58 * (f32)(s32)v);
        } else {
            a->state++;
            a->bC4 = a->bC1;
        }
        break;
    case 2:
        w = ((((a->t - a->t40) >> 8) * a->scale) >> 10) - a->bC6;
        if (w < a->bC7) {
            a->bC4 = a->bC1 + (s32)(a->f5C * (f32)w);
        } else {
            a->state++;
            a->bC4 = a->bC2;
        }
        break;
    case 3:
        break;
    case 4:
        v = (((a->t - a->t54) >> 8) * a->scale) >> 10;
        if ((s32)v < a->bC8) {
            a->bC4 = a->bCD - (s32)(a->f60 * (f32)(s32)v * (f32)a->bCD);
        } else {
            a->state++;
            a->bC4 = 0;
        }
        break;
    }
}
