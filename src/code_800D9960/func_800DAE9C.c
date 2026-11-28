#include "common.h"

typedef struct { u32 w0, w1; } Gfx_;
extern void func_80143B94(void);
extern void func_800DB420(s32, s32, s32, f32, f32);
extern void func_8000093C(s32);
extern s32 D_80152000[], D_80151FDC[], D_80151F10, D_8015202C, D_80150CEC[];
#define XT(i) (((u16 *)((u8 *)func_80143B94 + 0x152))[i])
#define YT(i) (((u16 *)((u8 *)func_80143B94 + 0x19E))[i])

void func_800DA6B4(s32 arg0, s16 arg1) {
    func_800DB420(arg0, D_8015202C, D_80152000[0], (f32)(XT(arg1) - 0x10), (f32)YT(arg1));
}

void func_800DA630(s32 arg0, s16 arg1, s16 arg2) {
    func_800DB420(arg0, D_80150CEC[arg1], D_80150CEC[arg2], (f32)XT(arg1), (f32)YT(arg1));
}

void func_800DAE9C(void) {
    u32 i;
    D_80151F10 = 0;
    for (i = 0; i < 3; i++) {
        func_8000093C(D_80151FDC[i]);
        D_80151FDC[i] = 0;
    }
    for (i = 0; i < 0x29; i++) {
        func_8000093C(D_80152000[i]);
        D_80152000[i] = 0;
    }
}

void func_800DC1B4(u8 *arg0) {
    Gfx_ *g = *(Gfx_ **)(arg0 + 0x18);
    Gfx_ *p;
    *(s16 *)(arg0 + 8) = 1;
    *(s16 *)(arg0 + 0xA) = 1;
    p = g++; p->w0 = 0xE200001C; p->w1 = 0x0F0A4000;
    p = g++; p->w0 = 0xFCFFFFFF; p->w1 = 0xFFFE793C;
    p = g++; p->w0 = 0xE3000A01; p->w1 = 0;
    if (*(s32 *)(arg0 + 0x1C) != 0) {
        p = g++;
        p->w0 = 0xDE010000;
        p->w1 = *(s32 *)(arg0 + 0x1C) - 0x80000000;
    } else {
        p = g++;
        p->w0 = 0xDF000000;
        p->w1 = 0;
    }
}
