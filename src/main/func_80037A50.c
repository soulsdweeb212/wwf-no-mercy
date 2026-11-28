#include "common.h"

/* identical to func_80027040 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void *D_800537E0;
extern s32 D_80091C80;
extern s32 D_8009FDEC;
extern s32 D_800A1120;
extern s32 D_800A1124;

s32 func_8001C7E0(s32, s32);
s32 func_8001CE80(s32);
void func_8001C5B0(s32, s32);
s64 func_80028624(u32, u32, u32, u32);
s64 func_80028528(u32, u32, u32, u32);

typedef struct {
    void *next;
    void *prev;
    u64 a;
    u64 b;
    s32 c0;
    s32 c1;
} Node80038820;

/* Reset the PI DMA queue node and its associated counters. */
void func_80037A50(void) {
    Node80038820 *p = D_800537E0;
    *(u64 *)&D_800A1120 = 0;
    D_80091C80 = 0;
    D_8009FDEC = 0;
    p->b = 0;
    p->a = 0;
    p->prev = p;
    p->next = p;
    p->c0 = 0;
    p->c1 = 0;
}

/* Start a PI DMA transfer: arg0 selects the direction, arg1 is the device address;
 * returns -1 if the PI is busy. */
s32 func_80025810(s32 arg0, s32 arg1) {
    if (*(volatile s32 *)0xA4800018 & 3) {
        return -1;
    }
    if (arg0 == 1) {
        func_8001C7E0(arg1, 0x40);
    }
    *(volatile s32 *)0xA4800000 = func_8001CE80(arg1);
    if (arg0 == 0) {
        *(volatile s32 *)0xA4800004 = 0x1FC007C0;
    } else {
        *(volatile s32 *)0xA4800010 = 0x1FC007C0;
    }
    if (arg0 == 0) {
        func_8001C5B0(arg1, 0x40);
    }
    return 0;
}

/* 64-bit divide/modulo wrapper: picks the signed or unsigned core from a2. */
s64 func_80028860(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a2) {
        return func_80028528(a0, a1, a2, a3);
    }
    return func_80028624(a0, a1, a2, a3);
}

s64 func_80028880(u32 a0, u32 a1, u32 a2, u32 a3) {
    if (a2) {
        func_80028528(a0, a1, a2, a3);
        return ((s64)a0 << 32) | (u32)a1;
    }
    func_80028624(a0, a1, a2, a3);
    return ((s64)0 << 32) | (u32)a3;
}
