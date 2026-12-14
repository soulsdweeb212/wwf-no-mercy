#include "common.h"

typedef struct { f32 a; f32 b; } Pair8;
typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0xE];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[8];
    s16 unk54;
    char pad56[0xA];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x20];
    SLOT_OF(Pair8) unk8C;
    char pad90[0x10];
    f32 unkA0;
} StateA6F0;
typedef struct {
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x82];
    s16 unk9E;
    char padA0[0x4F];
    u8 unkEF;
} SB8E8;
typedef struct {
    char pad0[0xEC];
    u8 unkEC;
} S9618;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern SB8E8 *D_8016B8E8;
extern s32 D_800A9950;
extern u16 D_8014D230[];
extern f64 D_80150120;
extern f64 D_80150128;
extern f64 D_80150130;
extern s8 D_8016B718[];
extern s8 D_8016B9E0;
void func_800FCEB4(s32);
u16 func_800FE7C8(s32, s32, s32 *);
s32 func_8012E040(s32);

void func_80104E18(void) {
    StateA6F0 *p = D_8015A6F0;
    s32 sp10;

    switch (p->unk4) {
    case 0:
        if (p->unk60 < D_80150120) {
            p->unkC = D_8014D230[p->unk54];
        } else {
            p->unk4 = 1;
        }
        break;
    case 1: {
        SB8E8 *t = D_8016B8E8;
        p->unkC = 4;
        if (D_8016B718[t->unk9E] == 0 && (t->unkEF & 1)) {
            if (D_800A9950 & 0x2000) {
                p->unk10 = 0x10;
            } else {
                p->unk10 = 0x4000;
            }
            D_8015A6F0->unkA0 = SLOT_PTR(Pair8, D_8015A6F0->unk8C)[0xE].a;
        } else {
            if (D_80159618->unkEC & 8) {
                D_8015A6F0->unk10 = func_800FE7C8(1, 7, &sp10);
            } else {
                D_8015A6F0->unk10 = func_800FE7C8(1, 6, &sp10);
            }
            D_8015A6F0->unkA0 = SLOT_PTR(Pair8, D_8015A6F0->unk8C)[sp10].a;
        }
        D_8015A6F0->unk4++;
        break;
    }
    case 2:
        switch (p->unk24) {
        case 2:
            if (D_8016B8E8->unk18 == 2) {
                if (p->unkA0 + D_80150128 > p->unk68) {
                    p->unkC = p->unk10;
                } else {
                    switch (p->unk48) {
                    case 0x14:
                    case 0x1E:
                        break;
                    default:
                        if (func_8012E040(p->unk20)) {
                            StateA6F0 *q = D_8015A6F0;
                            if (q->unk60 > D_80150130) {
                                if ((D_8016B8E8->unkEF & 1) && D_8016B9E0 == 3) {
                                    q->unkE = 0xF00;
                                } else if (func_8012E040(0x1F4)) {
                                    D_8015A6F0->unkE = 0xF00;
                                } else {
                                    D_8015A6F0->unkC = 0x10;
                                }
                            }
                        }
                        break;
                    }
                }
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 5:
        case 8:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
