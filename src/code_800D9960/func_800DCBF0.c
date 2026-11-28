#include "common.h"

extern void func_80010034(void *);
extern void func_80003BD0(void *, s32);
extern char D_801589D4[];
extern char D_80158D30[];
extern s32 D_80158E90;
extern s16 D_80158E94;
extern u8 D_80154638[];
extern char *D_801549D8[];
extern char *D_801549F8[];

void func_800DCBF0(void) {
    u32 i;
    s32 off;
    char *p;
    i = 0;
    p = D_80158D30;
    off = 0;
    D_80158E90 = 0;
    D_80158E94 = 0;
    do {
        char *q = p;
        p += 0x34;
        **(u32 **)(D_801589D4 + off) |= 0x80;
        off += 0xDC;
        i++;
        func_80010034(q);
    } while (i < 4);
}

