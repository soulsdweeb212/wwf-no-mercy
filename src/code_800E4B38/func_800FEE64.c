#include "common.h"

typedef struct { f32 a; char pad4[4]; } Tb;
typedef struct {
    s32 unk0;
    s32 state;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0xE];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[4];
    f32 unk68;
    char pad6C[0x14];
    u8 unk80;
    char pad81[1];
    u16 unk82;
    char pad84[8];
    Tb *unk8C;
    char pad90[0x10];
    f32 unkA0;
} Pl;
typedef struct { char pad[0x18]; s32 unk18; char pad1C[0x82]; s16 unk9E; char padA0[0x4F]; u8 unkEF; } En;
typedef struct { char pad[0x80]; u16 unk80; } En2;
extern s32 D_800A9950;
extern u16 D_8014D258[];
extern f64 D_8014FCF0, D_8014FCF8;
extern En2 *D_80159618;
extern Pl *D_8015A6F0;
extern s8 D_8016B718[];
extern En *D_8016B8E8;
void func_800FCEB4(s32);
u16 func_800FE7C8(s32, s32, s32 *);
s32 func_800FF1B4(void);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);

void func_800FEE64(void) {
    s32 t;
    s32 s;
    s32 a;
    s32 v;
    f32 f;
    Pl *p = D_8015A6F0;

    switch (p->state) {
    case 0:
        p->unkA0 = 0.0f;
        p->unkC = 4;
        if (p->unk82 & 0x80) {
            f = 175.0f;
            p->unk10 = 0x4000;
            goto set;
        }
        if (D_8016B718[D_8016B8E8->unk9E] == 0 && (D_8016B8E8->unkEF & 1)) {
            if (D_800A9950 & 0x2000) {
                p->unk10 = 0x10;
            } else {
                p->unk10 = 0x4000;
            }
            D_8015A6F0->unkA0 = D_8015A6F0->unk8C[14].a;
        } else {
            s = func_800FF1B4();
            if (D_8016B718[D_8016B8E8->unk9E] != 0 || (D_8015A6F0->unk80 & 1)) {
                if (s == -1) {
                    D_8015A6F0->unk10 = func_800FE7C8(1, 2, &t);
                    goto done;
                }
                a = 1;
            } else {
                if (s == -1) {
                    goto two;
                }
                a = 2;
            }
            D_8015A6F0->unk10 = func_800FE7C8(a, 3, &t);
            if ((u32)(t - 5) < 2) {
                D_8015A6F0->unkC |= D_8014D258[s];
            }
            goto done;
        two:
            D_8015A6F0->unk10 = func_800FE7C8(2, 2, &t);
        done:
            p = D_8015A6F0;
            f = p->unk8C[t].a;
        set:
            p->unkA0 = f;
        }
        D_8015A6F0->state++;
        break;
    case 1:
        switch (p->unk24) {
        case 2:
            if (D_8016B8E8->unk18 != 2) {
                break;
            }
            if (p->unk60 < D_8014FCF0 && func_8012E040(p->unk20)) {
                if (D_8015A6F0->unk48 == 8) {
                    goto hit;
                }
                if (D_8015A6F0->unk48 == 0xB) {
                hit:
                    if (D_8016B8E8->unkEF & 1) {
                        D_8015A6F0->unkE = 0xF00;
                    } else {
                        D_8015A6F0->unkC = 0x20;
                    }
                    break;
                }
            }
            if (D_8015A6F0->unk68 < D_8015A6F0->unkA0 + D_8014FCF8) {
                if (D_80159618->unk80 & 5) {
                    if (func_8012E040(D_8015A6F0->unk20)) {
                        v = func_8012DFF4();
                        if (v < 0xC8) {
                            D_8015A6F0->unkC = 0x10;
                        } else if (v < 0x258) {
                            D_8015A6F0->unkC = 0x20;
                        } else {
                            func_800FCEB4(0x77);
                        }
                    } else {
                        func_800FCEB4(0x77);
                    }
                } else {
                    D_8015A6F0->unkC = D_8015A6F0->unk10;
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
