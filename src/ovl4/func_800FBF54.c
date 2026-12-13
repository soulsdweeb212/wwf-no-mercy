#include "common.h"

typedef struct E {
    char p0[8]; s32 f8; char pC[8]; s32 f14; char p18[0x60]; s32 f78; char p7C[6]; u16 h82; char p84[0x10]; u16 h94; char p96[8]; s16 h9E; s16 hA0; char pA2[0x4C]; u8 bEE; char pEF[0x31]; char f120[0x238];
} E;
typedef struct { char p0[0x20]; s32 f20; char p24[0x24]; s32 f48; char p4C[0x14]; f32 f60; char p64[0x1C]; u8 b80; char p81; u16 h82; } S;
s8 func_800F0E0C(s32, s32);
void func_800F1EA4(void);
s32 func_800F2428(void);
void func_800F2968(s32);
s32 func_800F2B04(void);
s32 func_800F4B30(void);
void func_800F559C(void);
void func_800F75A8(void);
s32 func_800F7AAC(void);
void func_800F7BFC(void);
s32 func_800F7DB0(void);
s32 func_800FB4C0(E *);
void func_800FCEB4(s32);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s16 D_801459E8[];
extern s16 D_801459F4[];
extern f64 D_8014F7E0, D_8014F7E8, D_8014F7F0, D_8014F7F8, D_8014F800, D_8014F808, D_8014F810, D_8014F818;
extern E *D_80159618;
extern char D_80159674[];
extern S *D_8015A6F0;
extern E *D_8016B8E8;
extern E *D_8016B8EC;
extern E *D_8016B92C;
extern s8 D_8016B93C;
extern char D_8016B9C0[];
extern s8 D_8016B9E0;

void func_800FBF54(void) {
    s32 idx;
    E *e;
    s32 i;
    s32 a;
    s32 n;
    f64 lim;

    if (func_800F4B30()) {
        return;
    }
    if (func_800FB4C0(D_8016B8E8)) {
        func_800FCEB4(0x3D);
        return;
    }
    if (D_8015A6F0->h82 & 2) {
        if ((D_8015A6F0->b80 & 0x40) && D_8015A6F0->f60 > D_8014F7E0) {
            func_800FCEB4(0xA);
            return;
        }
        if (!(D_800A9950 & 0x400) && func_8012E040(0xC8)) {
            if (func_8012E040(D_801459F4[D_8016B9E0]) && !func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
                func_800FCEB4(0x24);
                return;
            }
            if (D_8015A6F0->f60 > D_8014F7E8) {
                func_800FCEB4(0xA);
                return;
            }
        }
    }
    if (D_8015A6F0->f48 == 0x19 || D_8015A6F0->f48 == 0x1A) {
        func_800F7BFC();
        return;
    }
    if (D_8015A6F0->f48 == 0x14 || D_8015A6F0->f48 == 0x1E) {
        func_800F75A8();
        return;
    }
    if (D_8015A6F0->f48 == 0x26 && func_800F7AAC()) {
        return;
    }
    if (D_8015A6F0->f48 == 0x28) {
        if (D_8015A6F0->f60 > D_8014F7F0) {
            func_800F2968(1);
            return;
        }
        if (D_8015A6F0->f60 < D_8014F7F8) {
            if (func_8012E040(D_801459E8[D_8016B93C])) {
                func_800FCEB4(9);
                return;
            }
            func_800FCEB4(1);
            return;
        }
        func_800FCEB4(0x30);
        return;
    }
    if ((D_8015A6F0->h82 & 2) && (D_8016B8E8->bEE & 4)) {
        if (D_8015A6F0->f60 > D_8014F800) {
            func_800FCEB4(0x30);
            return;
        }
        func_800FCEB4(2);
        return;
    }
    if (func_800F2B04()) {
        return;
    }
    idx = 0;
    if (D_80097EC0 & 0x3000) {
        if (D_80097EC0 & 0x1000) {
            idx = (s16)(D_8016B8E8->h9E ^ 2);
        }
        if (D_80097EC0 & 0x2000) {
            idx = D_8016B92C->h9E;
        }
        e = &D_8016B8EC[idx];
        if (e->hA0 != -1) {
            a = e->f8;
            if ((e->h82 & 1) && e->f14 == 0x50 && (e->f78 & 4) && !(e->bEE & D_8016B8E8->bEE & 4)) {
                if (D_8016B8E8->f8 == a) {
                    if (func_8012EA74(D_80159674, D_8016B9C0) < D_8014F808) {
                        func_800FCEB4(1);
                        return;
                    }
                } else if (func_8012EA74(D_80159674, e->f120) < D_8014F810) {
                    switch (D_8015A6F0->f48) {
                    case 0xF:
                    case 0x10:
                    case 0x13:
                        n = D_8015A6F0->f20;
                        break;
                    default:
                        n = D_8015A6F0->f20 / 2;
                        break;
                    }
                    if (func_8012E040(n)) {
                        func_800F559C();
                        return;
                    }
                }
            }
        }
    } else {
        e = D_8016B8EC;
        i = 0;
        lim = D_8014F818;
        for (; i < 4; i++, e++) {
            if (e->bEE & D_8016B8E8->bEE & 4) continue;
            if (e->hA0 == -1) continue;
            if (e->h9E == D_8016B8E8->h9E) continue;
            if (e->h94 & 1) continue;
            if (e->f14 != 0x50) continue;
            if (!(e->f78 & 4)) continue;
            if (e->f8 == D_8016B8E8->f8) {
                if (!(D_8016B8E8->h82 & D_80159618->h82 & 0x7FF)) continue;
                if (func_8012EA74(D_80159674, D_8016B9C0) < lim) {
                    func_800FCEB4(1);
                    return;
                }
            } else {
                a = e->f8;
                if (!(func_8012EA74(D_80159674, D_8016B8EC[a].f120) < lim)) continue;
                if (!(D_8016B8E8->h82 & D_8016B8EC[a].h82 & 0x7FF)) continue;
                switch (D_8015A6F0->f48) {
                case 0xF:
                case 0x10:
                case 0x13:
                    n = D_8015A6F0->f20;
                    break;
                default:
                    n = D_8015A6F0->f20 / 2;
                    break;
                }
                if (func_8012E040(n)) {
                    func_800F559C();
                    return;
                }
            }
        }
    }
    if (func_800F7DB0()) {
        return;
    }
    if ((D_80159618->bEE & 4) && func_800F2428()) {
        return;
    }
    func_800F1EA4();
}
