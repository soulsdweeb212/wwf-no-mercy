#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    char padE[0xA];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x20];
    s32 unk48;
    char pad4C[0x48];
    s8 unk94[6];
    s16 unk9A;
} StateA6F0;
typedef struct { f32 x, y, z; } Vec3f;
typedef struct {
    char pad0[0xD];
    s8 unkD[3];
} S310;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0xF8];
    Vec3f unk114[0x10];
    char pad1D4[0x13C];
    SLOT_OF(S310) unk310;
} S9618;
typedef struct {
    char pad0[0x154];
    f32 unk154;
} SB8E8;
typedef struct { s16 a; s16 b; } Pair;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern SB8E8 *D_8016B8E8;
extern Pair D_80145ED8[];
void func_800FCEB4(s32);
s32 func_80104B2C(void);

void func_80104860(void) {
    StateA6F0 *p = D_8015A6F0;
    s32 i;

    switch (p->unk4) {
    case 0:
        switch (p->unk48) {
        case 8:
        case 0x19:
            break;
        case 0x1A: {
            S9618 *t = D_80159618;
            for (i = 0; i < 6; i++) {
                if (t->unk14 == D_80145ED8[i].a && t->unk18 == D_80145ED8[i].b) {
                    break;
                }
            }
            if (i == 6) {
                return;
            }
            break;
        }
        default:
            func_800FCEB4(0);
            return;
        }
        D_8015A6F0->unk18 = func_80104B2C();
        D_8015A6F0->unk9A = 0;
        for (i = 0; i < 3; i++) {
            s8 c = SLOT_PTR(S310, D_80159618->unk310)->unkD[i];
            if (c == 0x14) {
                D_8015A6F0->unk94[D_8015A6F0->unk9A] = 9;
                D_8015A6F0->unk94[++D_8015A6F0->unk9A] = 0x11;
                D_8015A6F0->unk9A++;
            } else {
                D_8015A6F0->unk94[D_8015A6F0->unk9A] = c;
                D_8015A6F0->unk9A++;
            }
        }
        D_8015A6F0->unk4++;
    case 1: {
        Vec3f *e;
        StateA6F0 *q = D_8015A6F0;
        s32 n;
        e = D_80159618->unk114;
        n = q->unk18 - 1;
        q->unk18 = n;
        switch (q->unk48) {
        case 0x19:
        case 0x1A:
            if (n <= 0) {
                s32 c = 0;
                for (i = 0; i < q->unk9A; i++) {
                    if (e[q->unk94[i]].y - D_8016B8E8->unk154 > 50.0) {
                        c++;
                    }
                }
                {
                    StateA6F0 *r = D_8015A6F0;
                    if (c == r->unk9A) {
                        r->unk18++;
                    } else {
                        r->unkC = 0x10;
                        r->unk4++;
                    }
                }
            }
            break;
        case 8:
            if (n <= 0) {
                q->unkC = 0x10;
                q->unk4++;
            }
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
    case 2:
        if (p->unk24 != 0xE) {
            func_800FCEB4(0);
        }
        break;
    }
}
