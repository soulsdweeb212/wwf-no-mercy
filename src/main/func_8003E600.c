#include "common.h"

struct Inner { s32 pad0; s32 f4; };
struct Node { s16 f0; s16 pad2; s32 pad4; struct Inner *f8; s32 fC; };
extern void bzero(void *, s32);
extern void func_800384B0(void);
extern s32 D_80000300;
extern u8 D_80054B90[];
extern s16 D_80054B92;
extern s32 D_80054B94;
extern s16 D_80054BC2;
extern s32 D_80054BC4;
extern void *D_80054BC8;
extern void *D_80054BF0;
extern struct Node *D_80054BF4;
extern u8 D_80054C00[];
extern u8 D_80054C50[];
extern u8 D_80054CA0[];

void func_8003E600(void) {
    bzero(D_80054B90, 0x60);
    D_80054BF0 = D_80054B90;
    D_80054BF4 = (struct Node *)(D_80054B90 + 0x30);
    D_80054BC2 = 1;
    D_80054B92 = 1;
    D_80054BC4 = 0x80000000;
    D_80054B94 = 0x80000000;
    if (D_80000300 == 0) {
        D_80054BC8 = D_80054C50;
    } else if (D_80000300 == 2) {
        D_80054BC8 = D_80054CA0;
    } else {
        D_80054BC8 = D_80054C00;
    }
    D_80054BF4->f0 = 0x20;
    D_80054BF4->fC = D_80054BF4->f8->f4;
    while (*(volatile u32 *)0xA4400010 >= 0xB) {
    }
    *(volatile u32 *)0xA4400000 = 0;
    func_800384B0();
}
