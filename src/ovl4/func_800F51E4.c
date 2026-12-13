#include "common.h"

typedef struct {
    char p0[8]; s32 f8; char pC[8]; s32 f14; char p18[0x48]; s32 f60; char p64[0x1E]; u16 h82; char p84[0x12]; u16 h96; char p98[6]; s16 h9E; char pA0[0x49]; u8 uE9; char pEA[0x36]; char f120[1];
} E;
typedef struct { char p0[0x20]; s32 f20; char p24[0x3C]; f32 f60; } S;
void func_800F559C(void);
s32 func_800FD694(E *, E *);
s32 func_8012E040(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA74 */
f32 func_8012EA74(void *, void *);
#endif
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern f64 D_8014EF80;
extern f64 D_8014EF88;
extern f64 D_8014EF90;
extern f64 D_8014EF98;
extern E *D_80159618;
extern char D_80159674[];
extern S *D_8015A6F0;
extern E *D_8016B720;
extern E *D_8016B8E8;

s32 func_800F51E4(void) {
    s32 s0;

    if (D_80097EC0 & 0x2000) {
        if (D_80159618->f14 == 0x80 || D_80159618->f14 == 0x82) {
            return 0;
        }
        if (!(D_800A9950 & 0x40)) {
            if ((D_8016B8E8->h82 & 2) && !(D_8016B8E8->uE9 & 0x10)) {
                if ((D_80159618->uE9 & 0x10) && (D_80159618->h82 & 1) && !(D_8016B8E8->h96 & 0xC0) &&
                    (D_8016B720->h82 & 2) && D_8016B8E8->f60 == D_8016B720->f60 &&
                    func_8012EA74(D_80159674, D_8016B720->f120) < D_8014EF80) {
                    func_800F559C();
                    return 1;
                }
                if (!(D_80159618->uE9 & 0x10)) {
                    if (!(D_80159618->h82 & 2) || D_8016B8E8->f60 != D_80159618->f60 ||
                        !(D_8015A6F0->f60 < D_8014EF88)) {
                        func_800F559C();
                        return 1;
                    }
                    if (!(D_8016B8E8->h96 & 0xC0)) {
                        return 0;
                    }
                    func_800F559C();
                    return 1;
                }
            }
            if (D_8016B8E8->h82 & 1) {
                if (D_8016B8E8->uE9 & 0x10) {
                    if (D_80159618->h82 & 4) {
                        if (!(D_8016B720->h82 & 4) || !(D_80159618->uE9 & 0x10)) {
                            func_800F559C();
                            return 1;
                        }
                        return 0;
                    }
                    if (!(D_80159618->uE9 & 0x10)) {
                        if (!(D_80159618->h82 & 1)) {
                            if (D_8016B720->h82 & 4) {
                                return 0;
                            }
                            func_800F559C();
                            return 1;
                        } else if (D_8016B720->h82 & 1) {
                            func_800F559C();
                            return 1;
                        }
                    }
                } else if ((D_80159618->uE9 & 0x10) && (D_80159618->h82 & 4) && (D_8016B720->h82 & 1)) {
                    goto hit; /* goto kept: a tail copy here is cross-jumped into the same C->h82 & 1 test 7 lines up (jump2) */
                }
            }
        }
        if (!func_8012E040(D_8015A6F0->f20)) {
            return 0;
        }
        if (D_8016B8E8->h96 & 0xC0) {
            return 0;
        }
        if (!(D_8016B8E8->h82 & 1)) {
            return 0;
        }
        if (D_8016B720->h82 & 4) {
            return 0;
        }
        s0 = 0;
        if (func_8012EA74(D_80159674, D_8016B720->f120) < D_8014EF90) {
            if (!func_800FD694(D_8016B8E8, D_8016B720)) {
                s0 = 0x2BC;
            } else if (D_8016B720->f8 == D_8016B8E8->h9E) {
                s0 = 0x1F4;
            } else {
                s0 = 0xFA;
            }
        }
        if (!(D_8015A6F0->f60 > D_8014EF98)) {
            return 0;
        }
        if (!func_8012E040(s0)) {
            return 0;
        }
    hit:
        func_800F559C();
        return 1;
    }
    return 0;
}
