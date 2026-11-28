#include "common.h"

/* identical to func_80025810 in WCW / nWo  REVENGE (matched), with its names changed by decompdecomp */
extern void *g_80038820;
extern s32 D_80065120;
extern s32 D_80070480;
extern s32 D_80070B20;
extern s32 D_80070B24;

s32 func_80034440(s32, s32);
s32 func_80034AE0(s32);
void osInvalDCache(s32, s32);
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

void func_80027040(void);

/* Start a transfer into the fixed buffer 0x1FC007C0. Polls the controller/PI
 * status at 0xA4800018; if busy (bits 0-1) returns -1. Otherwise latches the
 * source address func_80034AE0(addr) into 0xA4800000 and the destination into
 * 0xA4800004 (channel 0) or 0xA4800010 (channel 1), with direction setup via
 * func_80034440/osInvalDCache. Returns 0. */
s32 func_80037290(s32 channel, s32 addr) {
    if (*(volatile s32 *)0xA4800018 & 3) {
        return -1;
    }
    if (channel == 1) {
        func_80034440(addr, 0x40);
    }
    *(volatile s32 *)0xA4800000 = func_80034AE0(addr);
    if (channel == 0) {
        *(volatile s32 *)0xA4800004 = 0x1FC007C0;
    } else {
        *(volatile s32 *)0xA4800010 = 0x1FC007C0;
    }
    if (channel == 0) {
        osInvalDCache(addr, 0x40);
    }
    return 0;
}


