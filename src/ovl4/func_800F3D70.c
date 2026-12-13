#include "common.h"

typedef struct SA {
    char pad0[0x20];
    s32 unk20;
    char pad24[0x1E];
    s16 unk42;
    char pad44[4];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
    char pad64[4];
    f32 unk68;
} SA;
typedef struct SB {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    u16 unk82;
    char pad84[0x1A];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    char padEA[0x22];
    s32 unk10C;
    char pad110[0x10];
    char unk120[0x238];
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_8016B8EC;
extern SB *D_8016B92C;
extern SB *D_80159618;
extern SB *D_8016B720;
extern const f64 D_8014EF18;
extern f64 D_8014EF20;
extern f64 D_8014EF28;
extern f64 D_8014EF30;
extern s8 D_8016B9CE;
extern s8 D_8016B9E1;
extern s8 D_8016B590;
extern s8 D_8016B93C;
extern s8 D_80159980;
extern s16 D_80145498[];
extern s16 D_801454A0[];
extern s16 D_801454A8[];
extern s16 D_801454B0[];
extern s16 D_801454BC[];
extern s32 D_80145484;
extern char D_80159674[];
s32 func_80138B14(s32);
s32 func_8012E040(s32);
s32 func_8012EC28(void *);
void func_8012EB34(void *, void *, f32 *);
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
s32 func_800FBEB4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800F0E78 */
s32 func_800F0E78(s32, s32, s32, s32);
#endif
void func_800FCEB4(s32);
void func_800FCFA4(s32 *);

void func_800F3D70(void) {
    SA *a;
    SB *e;
    SB *t;
    s32 i;
    s32 k;
    s32 v;
    s32 c;
    f32 m[10];

    if (func_80138B14(D_8016B8E8->unk9E)) {
        t = D_80159618;
        c = t->unkE9 & 0x10;
        e = t;
        if (c) {
            e = D_8016B720;
        }
        if (e->unk82 & 1) {
            if (D_8016B8E8->unk82 & 2) {
                func_800FCEB4(0x21);
            }
        } else if (e->unk82 & 4) {
            k = func_8012EC28(e->unk120);
            if (D_8015A6F0->unk42 == k) {
                func_800FCEB4(0x23);
            } else {
                func_800FCEB4(0x21);
            }
        }
        return;
    }
    if (func_8012E040(D_8015A6F0->unk20)) {
        e = D_8016B8EC;
        for (i = 0; i < 4; e++, i++) {
            if (e->unk9E != D_8016B8E8->unk9E && e->unk14 == 3) {
                func_8012EB34(e->unk120, D_80159674, m);
                if (m[4] < D_8014EF18
                    && func_8012E0DC(func_8012E294((s32)m[7], e->unk10C)) < 0x11C) {
                    v = 0x320;
                    if (e->unk9E == D_8016B92C->unk9E) {
                        v = 0x190;
                    }
                    if (func_8012E040(v)) {
                        func_800FCEB4(7);
                        return;
                    }
                }
            }
        }
    }
    if (func_800FBEB4()) {
        func_800FCEB4(0x3C);
        return;
    }
    a = D_8015A6F0;
    if ((u32)(a->unk48 - 0xF) < 2 || a->unk48 == 0x13 || a->unk60 > D_8014EF20) {
        if (func_8012E040(D_80145498[D_8016B9CE]) && !func_800F0E78(D_80159618->unk9E, 0x1B, 0x10, 1)) {
            func_800FCEB4(0x31);
            return;
        }
        func_800FCFA4(&D_80145484);
        return;
    }
    if (!(a->unk60 < D_8014EF28)) {
        return;
    }
    if (!func_8012E040(a->unk20)) {
        return;
    }
    if (D_80159618->unk8 == D_8016B8E8->unk9E) {
        switch (D_8015A6F0->unk48) {
        case 0xB:
            if (func_8012E040(D_801454A0[D_8016B9E1])) {
                func_800FCEB4(7);
                return;
            }
            break;
        case 8:
            if (func_8012E040(D_801454A8[D_8016B590])) {
                func_800FCEB4(7);
                return;
            }
            break;
        }
    }
    if (D_80159618->unk80 & 1) {
        return;
    }
    if (!(D_8015A6F0->unk68 < D_8014EF30)) {
        return;
    }
    if (!func_8012E040(D_801454B0[D_8016B93C])) {
        return;
    }
    if (func_8012E040(D_801454BC[D_80159980])) {
        if (!(D_80159618->unk80 & 4)) {
            func_800FCEB4(6);
        }
    } else {
        if (!(D_80159618->unk80 & 2)) {
            func_800FCEB4(1);
        }
    }
}
