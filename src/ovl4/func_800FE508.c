#include "common.h"

typedef struct St {
    u8 pad0[4];
    s32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[0x20 - 0xE];
    s32 unk20;
    s32 unk24;
    u8 pad28[0x48 - 0x28];
    s32 unk48;
    u8 pad4C[0x60 - 0x4C];
    f32 unk60;
    u8 pad64[0x82 - 0x64];
    u16 unk82;
} St;
typedef struct W {
    u8 pad0[0xEC];
    u8 unkEC;
    u8 padED[2];
    u8 unkEF;
} W;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W *D_80159618;
extern s32 D_800A9950;
extern f64 D_8014FCA0, D_8014FCA8;
void func_800F2968(s32);
void func_800FCEB4(s32);
u16 func_800FE7C8(s32, s32, s32);
s32 func_8012E040(s32);

void func_800FE508(void) {
    s32 action;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8015A6F0->unk82 & 0xE0FE) {
            D_8015A6F0->unkC = 0x4000;
        } else if (D_8016B8E8->unkEF & 1) {
            if (D_800A9950 & 0x2000) {
                D_8015A6F0->unkC = 0x10;
            } else {
                D_8015A6F0->unkC = 0x4000;
            }
        } else if (D_8015A6F0->unk48 == 0x14) {
            if (D_80159618->unkEC & 8) {
                D_8015A6F0->unkC = func_800FE7C8(1, 5, 0);
            } else {
                D_8015A6F0->unkC = func_800FE7C8(1, 4, 0);
            }
        } else {
            D_8015A6F0->unkC = func_800FE7C8(1, 0, 0);
        }
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (D_8015A6F0->unk24 == 8) {
            D_8015A6F0->unk4 = 2;
        } else {
            func_800FCEB4(0);
        }
    case 2:
        if (D_8015A6F0->unk24 == 1) {
            switch (D_8015A6F0->unk48) {
            case 0x11:
            case 0x12:
                if ((D_8015A6F0->unk82 & 0x103) && D_8015A6F0->unk60 > D_8014FCA0 && func_8012E040(D_8015A6F0->unk20)) {
                    func_800F2968(1);
                    return;
                }
                break;
            }
            if (D_8015A6F0->unk60 < D_8014FCA8) {
                if (func_8012E040(D_8015A6F0->unk20) && func_8012E040(0xFA)) {
                    D_8015A6F0->unk4 = 0;
                    return;
                }
                if (!(D_8016B8E8->unkEF & 1)) {
                    if (func_8012E040(D_8015A6F0->unk20)) {
                        switch (D_8015A6F0->unk48) {
                        case 1:
                        case 0xE:
                            action = 1;
                            break;
                        case 8:
                            D_8015A6F0->unkC = 0x10;
                            action = 0;
                            break;
                        case 0xB:
                            if (func_8012E040(0x1F4)) {
                                D_8015A6F0->unkC = 0x8000;
                            } else {
                                D_8015A6F0->unkC = 0x20;
                            }
                            action = 0;
                            break;
                        default:
                            action = 0;
                            break;
                        }
                    } else {
                        action = 0;
                    }
                } else {
                    action = 0;
                }
            } else {
                action = 0;
            }
            func_800FCEB4(action);
        }
        break;
    }
}
