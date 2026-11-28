#include "common.h"

/* identical to __osViSwapContext in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern s32 D_8005380C;
extern void *D_80054BF0;
extern void *D_80054BF4;
extern f64 D_80056410;
u32 func_80034AE0(void *);

typedef struct {
    s32 origin;
    s32 yScale;
    s32 vStart;
    u32 vBurst;
    u32 vIntr;
} ViFldRegs;

typedef struct {
    u8 pad0[8];
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u8 pad24[4];
    ViFldRegs fldRegs[2];
} ViMode;

typedef struct {
    u16 state;
    u16 pad2;
    void *framep;
    ViMode *modep;
    u32 features;
    u8 pad10[0x10];
    u32 xScale;
    f32 yFactor;
    u16 yOffset;
    u16 pad2A;
    u32 yScale;
} ViContext;

void func_800384B0(void) {
    ViContext *viNext;
    ViMode *viMode;
    ViContext *viCurr;
    u32 field;
    u32 origin;
    u32 hStart;
    u32 vstart;
    f64 nomValue;
    s32 tmp;

    field = 0;
    viNext = (ViContext *)D_80054BF4;
    viMode = viNext->modep;
    field = *(vu32 *)0xA4400010 & 1;
    origin = func_80034AE0(viNext->framep) + viMode->fldRegs[field].origin;

    if (viNext->state & 2) {
        viNext->xScale |= viMode->xScale & 0xFFFFF000;
    } else {
        viNext->xScale = viMode->xScale;
    }
    if (viNext->state & 4) {
        tmp = viMode->fldRegs[field].yScale & 0xFFF;
        nomValue = (f64)tmp;
        if (tmp < 0) {
            nomValue += D_80056410;
        }
        viNext->yScale = viNext->yFactor * (f32)nomValue;
        viNext->yScale |= viMode->fldRegs[field].yScale & 0xFFFFF000;
    } else {
        viNext->yScale = viMode->fldRegs[field].yScale;
    }

    vstart = (viMode->fldRegs[field].vStart - (D_8005380C << 16)) + D_8005380C;
    hStart = viMode->hStart;

    if (viNext->state & 0x20) {
        hStart = 0;
    }
    if (viNext->state & 0x40) {
        viNext->yScale = 0;
        origin = func_80034AE0(viNext->framep);
    }
    if (viNext->state & 0x80) {
        viNext->yScale = (viNext->yOffset << 16) & 0x3FF0000;
        origin = func_80034AE0(viNext->framep);
    }

    *(vu32 *)0xA4400004 = origin;
    *(vu32 *)0xA4400008 = viMode->width;
    *(vu32 *)0xA4400014 = viMode->burst;
    *(vu32 *)0xA4400018 = viMode->vSync;
    *(vu32 *)0xA440001C = viMode->hSync;
    *(vu32 *)0xA4400020 = viMode->leap;
    *(vu32 *)0xA4400024 = hStart;
    *(vu32 *)0xA4400028 = vstart;
    *(vu32 *)0xA440002C = viMode->fldRegs[field].vBurst;
    *(vu32 *)0xA440000C = viMode->fldRegs[field].vIntr;
    *(vu32 *)0xA4400030 = viNext->xScale;
    *(vu32 *)0xA4400034 = viNext->yScale;
    *(vu32 *)0xA4400000 = viNext->features;

    viCurr = (ViContext *)D_80054BF0;
    D_80054BF0 = viNext;
    D_80054BF4 = viCurr;
    *viCurr = *viNext;
}
