#include "common.h"

typedef struct W {
    char p0[0x24];
    f32 f24;
    f32 f28;
    f32 f2C;
    char p30[0x1C];
    f32 f4C;
    f32 f50;
    char p54[0x56];
    u16 hAA;
    char pAC[0xC];
    u8 b8;
    char pB9[2];
    u8 bBB;
} W;
extern f32 func_800290B0(f32);
extern void func_8002E020(s32, f32);
extern s32 D_8008D288;
extern f64 D_80055E80;
extern f64 D_80055E88;

void func_800289F0(W *w, s32 idx, f32 add) {
    f32 v;
    v = w->f2C;
    if (w->b8 != 0) {
        if (w->b8 >= w->hAA) {
            v = w->f4C + (v - w->f4C) / (f32)w->b8 * (f32)w->hAA;
        }
        w->f50 = v;
    }
    v += add + w->f24;
    if (v != w->f28) {
        w->f28 = v;
        v = func_800290B0(v * D_80055E80);
        if (v > D_80055E88) {
            v = 2.0f;
            w->bBB = 0;
        }
        func_8002E020(D_8008D288 + idx * 0x1C, v);
    }
}
