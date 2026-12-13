#include "common.h"

typedef struct E {
    char p0[8]; s32 f8; s32 fC; char p10[4]; s32 f14; char p18[0x6A]; u16 h82; char p84[0x10]; u16 h94; u16 h96; char p98[6]; s16 h9E; s16 hA0; char pA2[0x47]; u8 bE9; char pEA[7]; u8 bF1; char pF2[0x2E]; char f120[0x238];
} E;
typedef struct Q {
    char p0[0xC]; s16 hC; s16 hE; char p10[0x14]; s32 f24; char p28[0x1C]; s16 h44; char p46[2]; s32 f48; s16 h4C; s16 h4E; char p50[0xC]; s16 h5C; u16 h5E; char p60[0x20]; u8 b80; char p81; u16 h82;
} Q;
extern E *D_8016B8E8;
extern E *D_8016B8EC;
extern E *D_80159618;
extern Q *D_8015A6F0;
extern s32 D_80159628;
extern s32 D_800A9950;
extern s32 D_80097EC0;
extern char D_80159674[];
extern char D_8016B9C0[];
extern s32 D_8016B580[];
extern u8 D_8016B718[];
extern f64 D_8014EC68, D_8014EC70, D_8014EC78;
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
s32 func_8012DFF4(void);
void func_800F559C(void);
void func_800FD828(void);
void func_800FBF54(void);
void func_800F1740(void);
void func_800F2BBC(void);
void func_800F312C(void);
void func_800F356C(void);
void func_800F4164(void);
void func_800F473C(void);
void func_800FB64C(void);
void func_800FBA08(void);
void func_800FBBC0(void);
void func_800FC5F4(void);
void func_800FC6A8(void);
void func_800FC75C(void);
void func_800FC810(void);
s32 func_800FCB5C(void);
void func_800FCEB4(s32);
void func_800F49C8(void);
s32 func_800FCAFC(void);

void func_800F0EF0(void) {
    s32 i;
    s32 s0;
    E *e;
    Q *q;

    if (D_8016B8E8->bE9 & 1) {
        e = D_8016B8EC;
        for (i = 0; i < 4; i++, e++) {
            if (i == D_8016B8E8->h9E) continue;
            if (e->hA0 == -1) continue;
            if (!(e->bE9 & 2)) continue;
            if (e->bF1 & 2) break;
        }
        if (i == 4) {
            switch (D_8016B8E8->f14) {
            case 21: case 22: case 45: case 71: case 73: case 75: case 86: case 90: case 92: case 94: case 96: case 99:
                q = D_8015A6F0;
                if (!(q->b80 & 4) && q->h44 != D_8016B8E8->f14) {
                    q->h44 = D_8016B8E8->f14;
                    q->h5E--;
                    if ((s16)q->h5E < 0) {
                        q->b80 |= 4;
                        D_8015A6F0->h5E = func_8012DFF4() % 8;
                    }
                }
                break;
            default:
                D_8015A6F0->h44 = D_8016B8E8->f14;
                break;
            }
            if (D_8015A6F0->b80 & 8) {
                if (func_8012EA74(D_80159674, D_8016B9C0) > D_8014EC68 || !(D_8016B8E8->h82 & D_80159618->h82 & 0x7FF)) {
                    D_8015A6F0->b80 &= 0xF3;
                    return;
                }
            } else {
                if (D_8015A6F0->b80 & 4) {
                    s0 = (D_8016B8E8->h9E & 1) ^ 1;
                    e = &D_8016B8EC[s0];
                    if (e->f8 == D_8016B8E8->h9E && func_8012EA74(D_80159674, e->f120) < D_8014EC70) {
                        if (D_8016B8E8->f8 != s0) {
                            func_800F559C();
                        } else {
                            D_8015A6F0->b80 |= 8;
                        }
                        return;
                    }
                    s0 |= 2;
                    e = &D_8016B8EC[s0];
                    if (e->f8 == D_8016B8E8->h9E && func_8012EA74(D_80159674, e->f120) < D_8014EC78) {
                        if (D_8016B8E8->f8 != s0) {
                            func_800F559C();
                        } else {
                            D_8015A6F0->b80 |= 8;
                        }
                        return;
                    }
                }
                if (D_80159628 < 10) {
                    func_800FD828();
                    return;
                }
                if (D_8016B8E8->f8 == D_8016B8E8->fC) {
                    func_800F559C();
                }
            }
        }
    }
    if ((D_8016B8E8->bE9 & 2) && !(D_8016B8E8->bF1 & 2)) {
        e = D_8016B8EC;
        for (i = 0; i < 4; i++, e++) {
            if (i == D_8016B8E8->h9E) continue;
            if (e->hA0 == -1) continue;
            if (!(e->bE9 & 2)) continue;
            if (e->bF1 & 2) break;
        }
        if (i == 4) {
            if (D_80159628 < 10) {
                func_800FD828();
                return;
            }
            if (D_8016B8E8->f8 == D_8016B8E8->fC) {
                func_800F559C();
            }
        }
    }
    q = D_8015A6F0;
    switch (q->f24) {
    case 1:
    case 0x2B:
        if (q->h4C < 0x1E && q->h4E < 0x32 && D_8016B580[D_8016B8E8->h9E]) {
            D_8016B718[D_8016B8E8->h9E] = 1;
        } else {
            D_8016B718[D_8016B8E8->h9E] = 0;
        }
        if ((D_8016B8E8->h96 & 0x80) && D_8016B8E8->f14 == 0x81) {
            D_8015A6F0->hE = 0x10;
            return;
        }
        if (D_8016B8E8->f14 != 0x81) {
            if (D_80159628 >= 10) {
                func_800FBF54();
            } else {
                if (D_8015A6F0->h82 & 1) func_800F1740();
                if (D_8015A6F0->h82 & 2) func_800F1740();
                if (D_8015A6F0->h82 & 4) func_800F2BBC();
                if (D_8015A6F0->h82 & 0x20) func_800F312C();
                if (D_8015A6F0->h82 & 8) func_800F356C();
                if (D_8015A6F0->h82 & 0x40) func_800F4164();
                if (D_8015A6F0->h82 & 0x80) func_800F4164();
                if (D_8015A6F0->h82 & 0x10) func_800F473C();
                if (D_8015A6F0->h82 & 0x2000) func_800FB64C();
                if (D_8015A6F0->h82 & 0x4000) func_800FBA08();
                if (D_8015A6F0->h82 & 0x8000) func_800FBBC0();
            }
            if (D_8016B8E8->h82 & 0x3C0) {
                if (D_80159618->h82 & 0x3C0) {
                    func_800FC5F4();
                } else {
                    func_800FC6A8();
                }
            } else if (D_80159618->h82 & 0x3C0) {
                func_800FC75C();
            }
            if (D_80097EC0 & 0x100000) {
                func_800FC810();
            }
            if ((D_80097EC0 & 0x4000) && func_800FCB5C() && (D_80159618->h94 & 1)) {
                func_800FCEB4(0x90);
            }
        }
        if (D_80159628 < 10 && (D_8015A6F0->h82 & 0x100)) {
            func_800F49C8();
        }
        break;
    default:
        if (D_8016B8E8->f14 < 5) {
            if (D_8016B8E8->f14 >= 3 && q->h5C >= 0x97) {
                q->hE = 0xF00;
            }
        }
        if (D_8016B8E8->h82 & 8) {
            if (D_8016B8E8->h82 & 0x10) {
                func_800FCEB4(0x8A);
            } else {
                func_800FCEB4(0x88);
            }
        }
        break;
    }
    if (!(D_800A9950 & 0x2000)) {
        if (D_8015A6F0->f48 < 0x15) {
            if (D_8015A6F0->f48 >= 0xF && func_800FCAFC()) {
                D_8015A6F0->hE = 2;
                D_8015A6F0->hC = 2;
            }
        }
    }
}
