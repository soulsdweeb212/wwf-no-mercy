#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0x12];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
    char pad44[0x10];
    s16 unk54;
    char pad56[0x2A];
    u8 unk80;
} SA;
typedef struct SB {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    u16 unk82;
    char pad84[0x12];
    u16 unk96;
    u16 unk98;
    char pad9A[4];
    s16 unk9E;
    char padA0[0xA];
    s16 unkAA;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_8016B92C;
extern SB *D_8016B71C;
extern SB *D_80159618;
extern s32 D_800A9950;
#ifdef TARGET_PC
/* PC: these names are inside the objects at D_80159674 and D_8016B9C0. Variables of their own would be other
 * memory, and the compiler takes two names for two objects, so the PC goes through those objects. */
extern f32 D_80159674[3];
extern f32 D_8016B9C0[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif
extern s32 D_8014D1E8[];
extern u16 D_8014D218[];
extern u16 D_8014D220[];
s32 func_80138B14(s32);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(f32 *, f32 *);
#endif
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
void func_800FCEB4(s32);

void func_80106D44(void) {
    SB *b;
    SA *a0;
    SA *a2;
    SA *a3;
    SA *a4;
    SB *c;
    f32 *p;
    f32 *q;
    u16 fl;
    u16 t;
    u16 t0;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_800A9950 & 0x400) {
            break;
        }
        b = D_8016B8E8;
        fl = b->unk82;
        if (!(fl & 3)) {
            break;
        }
        if (fl & 2) {
            a0 = D_8015A6F0;
            if (!(a0->unk80 & 0x20)) {
                a0->unk4 = 3;
                return;
            }
            if (!(b->unk96 & 0x80)) {
                return;
            }
            if (!func_80138B14(b->unk9E)) {
                return;
            }
            if (D_8016B92C->unkAA < 0x80 || D_8016B71C->unkAA < 0x80) {
                if (func_8012E040(0xC8)) {
                    D_8015A6F0->unk4 = 3;
                }
            }
            return;
        }
        t0 = D_8014D218[D_8015A6F0->unk54];
        D_8015A6F0->unk4++;
        D_8015A6F0->unkC = D_8015A6F0->unk10 = t0 | 0xC;
        return;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 2:
        case 42:
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        case 1:
            if (!(D_8016B8E8->unk82 & 2)) {
                break;
            }
            D_8015A6F0->unk4 = 3;
            return;
        case 49:
            return;
        }
        break;
    case 2:
        a2 = D_8015A6F0;
        if (a2->unk24 != 1) {
            break;
        }
        if (D_8016B8E8->unk98 & 0x400) {
            a2->unk4 = 3;
        } else {
            a2->unkC = 0x400;
        }
        return;
    case 3:
        if (D_8015A6F0->unk24 != 1) {
            break;
        }
        if (!(D_8016B8E8->unk82 & 2)) {
            break;
        }
        if (!(D_80159618->unk82 & 1)) {
            break;
        }
        p = &D_80159674;
        q = &D_8016B9C0;
        if (func_8012E0DC(func_8012E294(func_8012EA9C(p, q), D_8014D1E8[D_8015A6F0->unk42])) < 0x155) {
            if (!(D_80159618->unk80 & 5)) {
                D_8015A6F0->unk4++;
            }
            c = D_80159618;
            if (c->unk14 == 0x82 && c->unk18 == 2) {
                D_8015A6F0->unk4++;
            }
            return;
        }
        a3 = D_8015A6F0;
        if (a3->unk42 & 1) {
            if (D_8015967C > D_8016B9C8) {
                a3->unkC = 0x400;
            } else {
                a3->unkC = 0x800;
            }
        } else if (*p > *q) {
            a3->unkC = 0x200;
        } else {
            a3->unkC = 0x100;
        }
        return;
    case 4:
        a4 = D_8015A6F0;
        t = D_8014D220[a4->unk42];
        a4->unkE = 0x8000;
        a4->unk4++;
        a4->unkC = t;
        return;
    case 5:
        if (D_8015A6F0->unk24 == 0x1A) {
            return;
        }
        break;
    default:
        return;
    }
    func_800FCEB4(0);
}
