#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[0x10];
    s32 unk18;
    char pad1C[4];
    s32 unk20;
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0xA];
    s16 unk56;
    char pad58[8];
    f32 unk60;
    char pad64[0x1E];
    u16 unk82;
} StateA6F0;
typedef struct {
    char pad0[8];
    s32 unk8;
    char padC[0x76];
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    s16 unkA0;
    char padA2[0x4C];
    u8 unkEE;
    u8 unkEF;
    char padF0[0x268];
} E358;
typedef struct {
    char pad0[0x14];
    s32 unk14;
} S9618;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern E358 *D_8016B8E8;
extern E358 *D_8016B8EC;
extern E358 *D_8016B92C;
extern u32 D_80097EC0;
extern f64 D_8014FF88;
extern s8 D_8016B9E0;
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
s32 func_80137D90(E358 *);
void func_800F2968(s32);
void func_800F559C(void);
void func_800FCEB4(s32);

void func_801028F0(void) {
    StateA6F0 *p = D_8015A6F0;

    switch (p->unk4) {
    case 0: {
        s32 r = func_8012DFF4();
        D_8015A6F0->unk4++;
        D_8015A6F0->unk18 = r % 28 + 8;
        break;
    }
    case 1: {
        s32 n;
        s32 v;
        if (p->unk24 != 1) {
            func_800FCEB4(0);
            break;
        }
        n = p->unk18 - 1;
        p->unk18 = n;
        if (n > 0) {
            if (func_80137D90(D_8016B8E8) == 0) {
                func_800FCEB4(0);
                break;
            }
            v = D_8015A6F0->unk56;
            if (v != D_80159618->unk14) {
                func_800FCEB4(0);
                break;
            }
            switch (v) {
            case 1:
            case 27:
            case 28:
            case 46:
                return;
            case 3:
            case 4:
            case 12:
                if (func_8012E040(0x32)) {
                    u32 f = D_80097EC0;
                    s32 j = 0;
                    if (f & 0x3000) {
                        E358 *e;
                        if (f & 0x1000) {
                            j = (s16)(D_8016B8E8->unk9E ^ 2);
                        }
                        if (f & 0x2000) {
                            j = D_8016B92C->unk9E;
                        }
                        e = &D_8016B8EC[j];
                        if (e->unkA0 != -1 && (e->unk82 & 1) && !(e->unkEE & D_8016B8E8->unkEE & 4)) {
                            s32 a;
                            if (D_8016B8E8->unk8 == e->unk8) {
                                func_800FCEB4(0x8F);
                                return;
                            }
                            switch (D_8015A6F0->unk48) {
                            case 0xF:
                            case 0x10:
                            case 0x13:
                                a = D_8015A6F0->unk20;
                                break;
                            default:
                                a = D_8015A6F0->unk20 / 2;
                                break;
                            }
                            if (func_8012E040(a)) {
                                func_800F559C();
                                return;
                            }
                        }
                    }
                }
                break;
            }
            {
                StateA6F0 *q = D_8015A6F0;
                if (q->unk60 > D_8014FF88 && (q->unk82 & 0x101)) {
                    s32 a;
                    if ((D_8016B8E8->unkEF & 1) && D_8016B9E0 == 3) {
                        a = (q->unk48 != 0xF) ? 0xC8 : 0;
                    } else {
                        a = 0xC8;
                    }
                    if (func_8012E040(a)) {
                        func_800F2968(1);
                    }
                }
            }
            break;
        }
        func_800FCEB4(0);
        break;
    }
    }
}
