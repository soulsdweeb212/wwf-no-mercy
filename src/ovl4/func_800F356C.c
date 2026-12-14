#include "common.h"

typedef struct P { char pad0[0x38]; s32 f38; union { s32 w; u16 h; } u3C; } P;
typedef struct E {
#ifdef TARGET_PC
    /* PC: the same text on more lines, because the macros of port.h make it long. */
    char p0[8]; s32 f8; char pC[0x92]; s16 h9E; s16 hA0; char pA2[0x47]; u8 bE9; char pEA[4]; u8 bEE; char pEF[2];
    u8 bF1; char pF2[0x1F2]; SLOT_OF(P) p2E4; char p2E8[0x70];
#else
    char p0[8]; s32 f8; char pC[0x92]; s16 h9E; s16 hA0; char pA2[0x47]; u8 bE9; char pEA[4]; u8 bEE; char pEF[2]; u8 bF1; char pF2[0x1F2]; P *p2E4; char p2E8[0x70];
#endif
} E;
typedef struct S { char p0[0x20]; s32 f20; char p24[0x1A]; s16 h3E; char p40[8]; s32 f48; char p4C[4]; s16 h50; char p52[0xE]; f32 f60; char p64[0x1C]; u8 b80; } S;
s8 func_800F0E0C(s32, s32);
void func_800F3D70(void);
s32 func_800F4BAC(void);
s32 func_800F51E4(void);
s32 func_800F5614(void);
s32 func_800F5770(void);
s32 func_800F5E5C(void);
s32 func_800F64AC(void);
s32 func_800F6524(void);
s32 func_800F7AAC(void);
void func_800F7BFC(void);
void func_800FCEB4(s32);
void func_800FCFA4(void *);
s32 func_8012E040(s32);
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern u8 D_8014543C[];
extern u8 D_80145450[];
extern s16 D_80145470[];
extern s16 D_8014547C[];
extern f64 D_8014EF00, D_8014EF08, D_8014EF10;
extern E *D_80159618;
extern S *D_8015A6F0;
extern E *D_8016B8E8;
extern E *D_8016B8EC;
extern s8 D_8016B93C;
extern s8 D_8016B9CE;
extern u8 D_8016B9E0;

void func_800F356C(void) {
    s32 t;
    s32 s1;
    s32 w;
    s32 i;
    s32 a;
    E *e;

    if ((D_800A9950 & 0x400) && (D_8016B8E8->bE9 & 0x10)) {
        func_800FCEB4(0x21);
        return;
    }
    if (func_800F4BAC()) {
        return;
    }
    if (func_800F51E4()) {
        return;
    }
    if (D_8015A6F0->f48 == 0x26 && func_800F7AAC()) {
        return;
    }
    if (func_800F5614() && func_800F5770()) {
        return;
    }
    if ((D_80097EC0 & 0x8000) && func_800F5E5C()) {
        return;
    }
    if (D_8015A6F0->b80 & 0x20) {
        func_800F3D70();
        return;
    }
    t = 0;
    s1 = func_800F64AC();
    switch (D_8015A6F0->f48) {
    case 2: case 8: case 11:
        a = D_8016B8E8->h9E;
        if (D_80159618->f8 == a && func_8012E040(D_8015A6F0->f20)) {
            if (func_8012E040(0x1C2)) {
                func_800FCEB4(0x21);
                return;
            }
            func_800FCEB4(7);
            return;
        }
        break;
    case 15: case 16: case 19:
        t = 0x12C;
        if (s1) {
            t = 0x320;
        }
        if (func_8012E040(D_8015A6F0->f20) && D_8015A6F0->h50 >= 0x3D && func_8012E040(D_8014547C[D_8016B9CE])) {
            if (!(D_8016B8E8->bEE & 4)) {
                func_800FCEB4(0x31);
                return;
            }
        }
        break;
    case 17: case 18:
        if (func_8012E040(D_8015A6F0->f20) && D_8015A6F0->f60 < D_8014EF00) {
            func_800FCFA4(D_8014543C);
            return;
        }
        break;
    case 25: case 26:
        func_800F7BFC();
        return;
    default:
        if ((u32)(D_8016B9E0 - 2) < 2 && func_8012E040(0xC8) && !func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
            func_800FCEB4(0x23);
            return;
        }
        if (D_8015A6F0->f60 > D_8014EF08) {
            if (func_8012E040(D_8014547C[D_8016B9CE]) && !func_800F0E0C(0x31, 5)) {
                func_800FCEB4(0x31);
                return;
            }
            t = 0x12C;
            if (s1) {
                t = 0x258;
            }
        } else {
            t = 0xC8;
            if (s1) {
                t = 0x190;
            }
        }
        break;
    }
    if (func_8012E040(D_8015A6F0->f20)) {
        if (D_8015A6F0->f48 == 0xF) {
            if (D_8016B8E8->bEE & 4) {
                if (func_8012E040(t) && (SLOT_PTR(P, D_8016B8E8->p2E4)->u3C.h & 0x400) && func_800F6524()) {
                    return;
                }
                if (D_8016B8E8->bE9 & 0x10) {
                    func_800FCEB4(0x21);
                    return;
                }
            }
            if (func_8012E040(D_8015A6F0->f20) && func_8012E040(t)) {
                w = SLOT_PTR(P, D_8016B8E8->p2E4)->f38;
                if ((w & 0x40040) == 0x40040) {
                    if (!func_8012E040(0x1F4)) {
                        func_800FCEB4(0x43);
                        return;
                    }
                    if (func_800F6524()) {
                        return;
                    }
                } else {
                    if ((w & 0x40) && func_800F6524()) {
                        return;
                    }
                    if (SLOT_PTR(P, D_8016B8E8->p2E4)->f38 & 0x40000) {
                        func_800FCEB4(0x43);
                        return;
                    }
                }
            }
            if (D_8016B8E8->bE9 & 0x10) {
                func_800FCEB4(0x21);
                return;
            }
        } else {
            if (D_8016B8E8->bEE & 4) {
                if (func_8012E040(t)) {
                    P *q = SLOT_PTR(P, D_8016B8E8->p2E4);
#ifdef TARGET_PC
                    /* PC: the N64 reads the 16-bit number at +0x3C and the two bytes behind it as one number.
                     * 0xA000000 lies in its high half, the number at +0x3C: 0xA00 there. */
                    if ((q->u3C.h & 0xA00) == 0xA00) {
#else
                    if ((q->u3C.w & 0xA000000) == 0xA000000) {
#endif
                        if (!func_8012E040(0x1F4)) {
                            func_800FCEB4(0x43);
                            return;
                        }
                        if (func_800F6524()) {
                            return;
                        }
                    } else {
                        if ((q->u3C.h & 0x200) && func_800F6524()) {
                            return;
                        }
                        if (SLOT_PTR(P, D_8016B8E8->p2E4)->u3C.h & 0x800) {
                            func_800FCEB4(0x43);
                            return;
                        }
                    }
                }
                if (D_8015A6F0->f48 == 0x10) {
                    if (SLOT_PTR(P, D_8016B8E8->p2E4)->u3C.h & 0x100) {
                        func_800FCEB4(2);
                        return;
                    }
                } else if (D_8016B8E8->bE9 & 0x10) {
                    func_800FCEB4(0x21);
                    return;
                }
            }
            if (func_8012E040(D_8015A6F0->f20) && func_8012E040(t)) {
                w = SLOT_PTR(P, D_8016B8E8->p2E4)->f38;
                if ((w & 0x20020) == 0x20020) {
                    if (!func_8012E040(0x1F4)) {
                        func_800FCEB4(0x43);
                        return;
                    }
                    if (func_800F6524()) {
                        return;
                    }
                } else {
                    if ((w & 0x20) && func_800F6524()) {
                        return;
                    }
                    if (SLOT_PTR(P, D_8016B8E8->p2E4)->f38 & 0x20000) {
                        func_800FCEB4(0x43);
                        return;
                    }
                }
            }
            a = D_80145470[D_8016B93C];
            if (D_8015A6F0->f60 < D_8014EF10 && func_8012E040(a)) {
                if (func_8012E040(D_8015A6F0->h3E * 10)) {
                    func_800FCFA4(D_8014543C);
                    return;
                }
                func_800FCFA4(D_80145450);
                return;
            }
        }
    }
    if (func_8012E040(D_8015A6F0->f20) && (u32)(D_8016B9E0 - 2) < 2 && func_8012E040(0x1F4) && !func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
        func_800FCEB4(0x23);
        return;
    }
    if (D_8016B8E8->bE9 & 0x10) {
        func_800FCEB4(0x21);
    }
    if (D_80097EC0 & 0x1000) {
        e = D_8016B8EC;
        for (i = 0; i < 4; i++, e++) {
            if (e->hA0 != -1 && (e->bE9 & 2) && (e->bF1 & 2)) {
                func_800FCEB4(0x21);
                return;
            }
        }
    }
}
