#include "common.h"

typedef struct Brain { /* 0xB0 bytes, D_801596C0[man] */
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x5C];
    u8 unk80;
    u8 pad81;
    u16 unk82;
} Brain;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x80];
    u16 unk80;
    u16 unk82;
    u8 pad84[0x6A];
    u8 unkEE;
} Man;

extern s16 D_80145394[];
extern f32 D_801453A0[];
extern Man *D_80159618;
extern s8 D_80159980;
extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;
extern s8 D_8016B93C;
extern s8 D_8016B9E0;

s32 func_800F28E0(void);
void func_800FCEB4(s32);
s32 func_800FD694(Man *, Man *);
s32 func_8012E040(s32);

void func_800F25D4(void) {
    s32 chance;
    s32 strong;
    u8 flags;

    chance = (s16)(D_8015A6F0->unk20 * D_801453A0[D_8016B93C] * 1.2);
    flags = D_8016B8E8->unkEE;
    if (flags & 4) {
        chance *= 1.75;
    }
    if (flags & 2) {
        chance *= 1.5;
    }
    if (D_8015A6F0->unk82 & 2) {
        if (D_8015A6F0->unk80 & 0x40) {
            chance *= 1.25;
        }
    }
    if (D_8016B8E8->unk82 & 4) {
        if (D_8016B9E0 == 2) {
            chance *= 1.15;
        }
        if (D_8016B9E0 == 3) {
            chance *= 1.3;
        }
    }
    if (!func_800FD694(D_8016B8E8, D_80159618)) {
        chance *= 1.5;
    }
    strong = D_80145394[D_80159980];
    if (D_8015A6F0->unk82 & 2) {
        strong += 50;
    }
    if (D_80159618->unk80 & 0xC0) {
        chance = 100;
        strong = 1000;
    }
    if ((D_8015A6F0->unk80 & 0x40) && (D_8015A6F0->unk82 & 2)) {
        if (!func_8012E040(chance)) {
            return;
        }
        if (func_8012E040(strong)) {
            if (func_800F28E0()) {
                func_800FCEB4(6);
            } else {
                func_800FCEB4(9);
            }
        } else {
            func_800FCEB4(1);
        }
    } else if (func_8012E040(chance)) {
        if (func_8012E040(strong)) {
            if (func_800F28E0()) {
                func_800FCEB4(6);
            } else {
                func_800FCEB4(9);
            }
        } else {
            if (func_800F28E0()) {
                func_800FCEB4(1);
            } else {
                func_800FCEB4(2);
            }
        }
    } else if (D_8016B8E8->unkEE & 6) {
        if (func_8012E040(chance)) {
            func_800FCEB4(0x30);
        } else {
            func_800FCEB4(0x27);
        }
    } else if (func_8012E040(D_8015A6F0->unk20)) {
        func_800FCEB4(0x29);
    } else {
        func_800FCEB4(0x20);
    }
}
