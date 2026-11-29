#include "common.h"

typedef struct E {
    char p0[8]; s32 f8; char pC[8]; s32 f14; char p18[0x60]; s32 f78; char p7C[6]; u16 h82; char p84[0x10]; u16 h94; char p96[8]; s16 h9E; s16 hA0; char pA2[0x4C]; u8 bEE; char pEF[0x31]; char f120[0x238];
} E;
typedef struct {
    s32 f8; char pC[8]; s32 f14; char p18[0x60]; s32 f78; char p7C[6]; u16 h82; char p84[0x10]; u16 h94; char p96[8]; s16 h9E; s16 hA0; char pA2[0x4C]; u8 bEE; char pEF[0x31]; char f120[0x238]; char end[8];
} E8;
typedef struct { char p0[0x20]; s32 f20; char p24[0x1A]; s16 h3E; char p40[8]; s32 f48; u16 h4C; char p4E[2]; s16 h50; char p52[0xE]; f32 f60; char p64[0x1C]; u8 b80; char p81; u16 h82; } S;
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
f32 func_8012EA74(void *, void *);
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s16 D_801452D4[];
extern s16 D_801452E0[];
extern s8 D_801452EC[];
extern f64 D_8014EC80, D_8014EC88, D_8014EC90, D_8014EC98, D_8014ECA0, D_8014ECA8, D_8014ECB0, D_8014ECB8;
extern E *D_80159618;
extern char D_80159674[];
extern S *D_8015A6F0;
extern E *D_8016B8E8;
extern E *D_8016B8EC;
extern E *D_8016B92C;
extern s8 D_8016B93C;
extern char D_8016B9C0[];
extern s8 D_8016B9E0;

void func_800F1740(void) {
    s32 idx;
    E *e;
    E8 *p;
    s32 i;
    s32 a;
    s32 n;
    s32 k;
    f64 lim;

    if (func_800F4B30()) {
        return;
    }
    if (func_800FB4C0(D_8016B8E8)) {
        func_800FCEB4(0x3D);
        return;
    }
    if (D_8015A6F0->h82 & 2) {
        if ((D_8015A6F0->b80 & 0x40) && D_8015A6F0->f60 > D_8014EC80) {
            goto call_a;
        }
        if (!(D_800A9950 & 0x400) && func_8012E040(0xC8)) {
            if (func_8012E040(D_801452E0[D_8016B9E0]) && !func_800F0E0C(0x21, 0xA) && !func_800F0E0C(0x22, 0xA)) {
                func_800FCEB4(0x24);
                return;
            }
            if (D_8015A6F0->f60 > D_8014EC88) {
            call_a:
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
        if (D_8015A6F0->f60 > D_8014EC90) {
            func_800F2968(1);
            return;
        }
        if (D_8015A6F0->f60 < D_8014EC98) {
            if (func_8012E040(D_801452D4[D_8016B93C])) {
                func_800FCEB4(9);
                return;
            }
            goto call_1;
        }
        func_800FCEB4(0x30);
        return;
    }
    if ((D_8015A6F0->h82 & 2) && (D_8016B8E8->bEE & 4)) {
        if (D_8015A6F0->f60 > D_8014ECA0) {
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
        if (e->hA0 == -1) {
            goto tail;
        }
        if (!(e->h82 & 1) || e->f14 != 0x50 || (e->bEE & D_8016B8E8->bEE & 4)) {
            goto tail;
        }
        a = e->f8;
        if (!(e->f78 & 4)) {
            goto tail;
        }
        if (D_8016B8E8->f8 == a) {
            if (func_8012EA74(D_80159674, D_8016B9C0) < D_8014ECA8) {
                goto call_1;
            }
            goto tail;
        }
        if (!(func_8012EA74(D_80159674, e->f120) < D_8014ECB0)) {
            goto tail;
        }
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
        hit:
            func_800F559C();
            return;
        }
    } else {
        e = D_8016B8EC;
        p = (E8 *)&e->f8;
        i = 0;
        lim = D_8014ECB8;
        for (; i < 4; i++, p++) {
            if (p->bEE & D_8016B8E8->bEE & 4) continue;
            if (p->hA0 == -1) continue;
            if (p->h9E == D_8016B8E8->h9E) continue;
            if (p->h94 & 1) continue;
            if (p->f14 != 0x50) continue;
            if (!(p->f78 & 4)) continue;
            if (p->f8 == D_8016B8E8->f8) {
                if (!(D_8016B8E8->h82 & D_80159618->h82 & 0x7FF)) continue;
                if (func_8012EA74(D_80159674, D_8016B9C0) < lim) {
                call_1:
                    func_800FCEB4(1);
                    return;
                }
            } else {
                a = p->f8;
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
                if (func_8012E040(n)) goto hit;
            }
        }
    }
tail:
    if (D_80097EC0 & 0x10000) {
        switch (D_8015A6F0->f48) {
        case 0xF:
        case 0x10:
        case 0x13:
            if (D_8015A6F0->h3E >= 0x47) {
                k = (s16)((s16)D_8015A6F0->h4C / 50);
                if (k >= 6) {
                    k = 5;
                }
                if (D_8015A6F0->h50 > D_801452EC[k] && !func_800F0E0C(0x13, 5)) {
                    func_800FCEB4(0x7F);
                    return;
                }
            }
            break;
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
