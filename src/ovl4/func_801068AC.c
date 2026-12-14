#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[4];
    s16 unk50;
    s16 unk52;
    char pad54[0xC];
    f32 unk60;
    char pad64[0x1C];
    u8 unk80;
    char pad81[0xB];
    SLOT_OF(struct SA) unk8C;
} SA;
typedef struct SB {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    u16 unk82;
    char pad84[0x12];
    u16 unk96;
    char pad98[0x56];
    u8 unkEE;
    char padEF[5];
    u8 unkF4;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern s8 D_8016B9CE;
extern f64 D_801502F8;
extern f64 D_80150300;
extern u16 D_8014D228[];
s32 func_80106C7C(s32);
s32 func_8012E040(s32);
void func_8010A084(void);
void func_800FCEB4(s32);

void func_801068AC(void) {
    SA *a0;
    SA *a1;
    SA *a2;
    SA *a3;
    SB *b0;
    SB *b1;
    SB *c;
    u16 fl;
    u16 t;

    switch (D_8015A6F0->unk4) {
    case 0:
        a0 = D_8015A6F0;
        b0 = D_8016B8E8;
        a0->unk18 = 0;
        fl = b0->unk82;
        if (fl & 4) {
            func_800FCEB4(0);
            return;
        }
        if (fl & 1) {
            if (!func_80106C7C(a0->unk52)) {
                func_800FCEB4(0);
                return;
            }
        } else if (fl & 2) {
            if ((a0->unk80 & 0x20) && (b0->unk96 & 0xC0)) {
                func_800FCEB4(0);
                return;
            }
        } else {
            return;
        }
        D_8015A6F0->unkE = 4;
        t = D_8014D228[D_8015A6F0->unk52];
        D_8015A6F0->unk4++;
        D_8015A6F0->unkC = D_8015A6F0->unk10 = t | 4;
        return;
    case 1:
        a1 = D_8015A6F0;
        switch (a1->unk24) {
        case 1:
            if (++a1->unk18 >= 0x1F) {
                break;
            }
            a1->unkE = 4;
            a1->unkC = a1->unk10;
            return;
        case 2:
        case 0xA:
            D_8015A6F0->unk4++;
            return;
        }
        break;
    case 2:
        switch (D_8016B8E8->unk14) {
        case 3:
        case 0x9E:
        case 0x9F:
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            return;
        case 0xA:
            D_8015A6F0->unk4++;
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        }
        break;
    case 3:
        b1 = D_8016B8E8;
        if (b1->unk14 != 0xA) {
            break;
        }
        D_8015A6F0->unkC = 4;
        if (b1->unkF4 & 2) {
            D_8015A6F0->unk4++;
        }
        return;
    case 4:
        a2 = D_8015A6F0;
        if (a2->unk24 != 0x19) {
            break;
        }
        if (D_8016B8E8->unkF4 & 8) {
            a2->unkC = 4;
            return;
        }
        switch (a2->unk48) {
        case 0x13:
            D_8015A6F0->unkC = 4;
        case 0xF:
        case 0x10:
            do {
                if (D_8016B9CE == 2) {
                    return;
                }
                if (D_8016B8E8->unkEE & 2) {
                    return;
                }
            } while (0);
            if (D_8015A6F0->unk50 < 0x1F) {
                return;
            }
            if (func_8012E040(0xC8)) {
                D_8015A6F0->unkC = 4;
                func_8010A084();
            }
            return;
        case 38:
            if (!(D_80159618->unk80 & 0x80)) {
                D_8015A6F0->unkC = 4;
            }
            return;
        case 48:
        case 49:
            D_8015A6F0->unkC = 4;
            D_8015A6F0->unkE = 0x10;
            return;
        }
        c = D_80159618;
        if (c->unk80 & 1) {
            D_8015A6F0->unkC = 4;
            return;
        }
        a3 = D_8015A6F0;
        if (a3->unk60 < SLOT_PTR(struct SA, a3->unk8C)->unk60 + D_801502F8 && a3->unk60 > D_80150300 && c->unk14 != 3) {
            return;
        }
        D_8015A6F0->unkC = 4;
        D_8015A6F0->unkE = 0x10;
        return;
    default:
        return;
    }
    func_800FCEB4(0);
}
