#include "common.h"

typedef struct {
    char pad0[0x1C];
    s32 unk1C;
    s32 unk20;
    char pad24[0x18];
    s16 unk3C;
    s16 unk3E;
    char pad40[0xC];
    s16 unk4C;
    char pad4E[0x12];
    f32 unk60;
} Pl;
typedef struct {
    char pad0[8];
    s32 unk8;
    char padC[8];
    s32 unk14;
    char pad18[0xD1];
    u8 unkE9;
    char padEA[5];
    u8 unkEF;
} Wr;
typedef struct { char pad[0x9E]; s16 unk9E; } En;
extern char D_80145650[], D_80145668[];
extern f32 D_80145688[];
extern s16 D_8014569C[][4];
extern f64 D_8014F128, D_8014F130, D_8014F138, D_8014F140, D_8014F148;
extern Wr *D_80159618;
extern Pl *D_8015A6F0;
extern s8 D_8016B590, D_8016B93C;
extern En *D_8016B8E8;
void func_800F2968(s32);
void func_800FCEB4(s32);
void func_800FCFA4(void *);
s32 func_8012E040(s32);

void func_800F6FA4(void) {
    s32 r;
    s32 n;
    s32 x;
    Pl *p;

    if (D_80159618->unk8 != D_8016B8E8->unk9E) {
        return;
    }
    if (D_80159618->unk14 == 7) {
        if (D_8015A6F0->unk4C >= 100) {
            r = func_8012E040(D_8014569C[0][D_8016B590] * D_8014F128);
        } else {
            r = func_8012E040(D_8014569C[0][D_8016B590] * D_8014F130);
        }
        if (r) {
            func_800FCEB4(0x2F);
        } else {
            func_800FCEB4(0x2E);
        }
        return;
    }
    if (D_8015A6F0->unk60 > D_8014F138) {
        if (func_8012E040(D_8014569C[1][D_8016B590] * D_80145688[D_8016B93C])) {
            func_800FCFA4(D_80145668);
            return;
        }
        if (func_8012E040(200)) {
            func_800F2968(2);
            return;
        }
        func_800FCFA4(D_80145650);
        return;
    }
    if (D_8015A6F0->unk1C != 6 && D_8015A6F0->unk3C - D_8015A6F0->unk4C >= 0x65) {
        if (func_8012E040(600)) {
            func_800FCEB4(0x20);
            return;
        }
    }
    n = D_8015A6F0->unk20;
    n += D_8015A6F0->unk3E;
    n = n * D_8014F140 * D_80145688[D_8016B93C];
    switch (D_80159618->unk14) {
    case 0x23:
        n = n * D_8014F140;
        break;
    case 0x26:
        n = n * D_8014F140;
        break;
    case 0x27:
        n = n * D_8014F148;
        break;
    }
    p = D_8015A6F0;
    x = p->unk1C;
    if (x < 7) {
        if (x >= 5) {
            if ((D_80159618->unkE9 & 8) && p->unk4C - p->unk3C >= 0x29) {
                n = 1000;
            }
        }
    }
    if (!func_8012E040(n)) {
        return;
    }
    r = func_8012E040((D_80159618->unkEF & 1) ? D_8014569C[0][D_8016B590] : D_8014569C[1][D_8016B590]);
    if (r) {
        func_800FCEB4(0x2F);
    } else {
        func_800FCEB4(0x2E);
    }
}
