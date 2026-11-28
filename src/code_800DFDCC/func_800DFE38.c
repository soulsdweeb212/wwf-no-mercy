#include "common.h"

extern char D_8015467C[];
extern char D_80154B94[];
extern char D_801551A8[];
extern char D_80155704[];
extern char D_80155B64[];

void func_800DFDCC(void) {
    s32 off;
    u32 i;
    i = 0;
    off = 0;
    do {
        *(*(u32 **)(D_8015467C + off)) &= ~0x80;
        *(*(u32 **)(D_80155B64 + off)) &= ~0x80;
        *(*(u32 **)(D_80155704 + off)) &= ~0x80;
        i++;
        off += 0xDC;
    } while (i < 4);
}

void func_800DFE38(void) {
    s32 off;
    u32 i;
    i = 0;
    off = 0;
    do {
        *(*(u32 **)(D_80154B94 + off)) |= 0x80;
        *(*(u32 **)(D_8015467C + off)) |= 0x80;
        *(*(u32 **)(D_80155B64 + off)) |= 0x80;
        *(*(u32 **)(D_80155704 + off)) |= 0x80;
        *(*(u32 **)(D_801551A8 + 4 + off)) |= 0x80;
        i++;
        off += 0xDC;
    } while (i < 4);
}
