#include "common.h"

extern s8 D_80144C1C[];
extern void func_8000CA18(void *, s16, s16);
extern void func_80010800(s32, s32);
extern void func_800DC5A8(void *, void *);
typedef struct { u32 a; u32 b; } G;

s32 func_800DC52C(void *arg0) {
    u32 i;
    u32 j;
    s32 best;
    s32 bestIdx;
    s32 t;
    u16 *p;
    best = 0;
    bestIdx = 0;
    p = *(u16 **)((s8 *)arg0 + 0x24);
    for (i = 0; i < 16; i++) {
        s32 v = *p++;
        if (v == 0xFFFF) continue;
        for (j = 0; j < 3; j++) {
            t = (v >> D_80144C1C[j]) & 0x1F;
            if (best < t) {
                best = t;
                bestIdx = j;
            }
        }
    }
    return bestIdx & 0xFF;
}

void func_800DC6A4(void *arg0, s16 arg1, s16 arg2, s32 arg3) {
    G *g;
    G *h;
    func_8000CA18(arg0, arg1, arg2);
    if ((arg3 & 0xFF) == 0x10) {
        arg3 = func_800DC52C(arg0);
    }
    func_80010800(*(s32 *)((s8 *)arg0 + 0x24), arg3 & 0xFF);
    g = *(G **)((s8 *)arg0 + 0x18);
    h = g++;
    h->a = 0xE200001C;
    h->b = 0x504240;
    h = g++;
    h->a = 0xFC121824;
    h->b = 0xFF33FFFF;
    h = g++;
    h->a = 0xE3000A01;
    h->b = 0;
}

void func_800DC75C(void *arg0, void *arg1) {
    G *g;
    G *h;
    s32 c;
    u16 a = *(u16 *)((s8 *)arg1 + 4);
    func_8000CA18(arg0, a + 1, a);
    c = func_800DC52C(arg0);
    func_800DC5A8(arg0, arg1);
    func_80010800(*(s32 *)((s8 *)arg0 + 0x24), c & 0xFF);
    g = *(G **)((s8 *)arg0 + 0x18);
    h = g++;
    h->a = 0xE200001C;
    h->b = 0x504240;
    h = g++;
    h->a = 0xFC121824;
    h->b = 0xFF33FFFF;
    h = g++;
    h->a = 0xE3000A01;
    h->b = 0;
}

void func_800DC818(void *arg0, void *arg1) {
    *(s32 *)((s8 *)arg0 + 0x20) = *(s32 *)arg1;
    *(s32 *)((s8 *)arg0 + 0x24) = *(s32 *)((s8 *)arg1 + 4);
    func_8000CA18(arg0, 0, 0);
    *(s32 *)((s8 *)arg0 + 0x20) = 0;
    *(s32 *)((s8 *)arg0 + 0x24) = 0;
}
