#include "common.h"

typedef struct St {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 pad24[0x3C - 0x24];
    s16 unk3C;
    s16 unk3E;
    u8 pad40[0x4C - 0x40];
    s16 unk4C;
    u8 pad4E[0x60 - 0x4E];
    f32 unk60;
} St;
typedef struct W2 {
    u8 pad0[8];
    s32 unk8;
    u8 padC[0x78 - 0xC];
    s32 unk78;
    u8 pad7C[0xE9 - 0x7C];
    u8 unkE9;
} W2;
typedef struct W {
    u8 pad0[0x9E];
    s16 unk9E;
} W;
extern St *D_8015A6F0;
extern W *D_8016B8E8;
extern W2 *D_80159618;
extern s8 D_8016B93C;
extern s8 D_8016B9E1;
extern s16 D_80145648[];
extern f32 D_80145634[];
extern f64 D_8014F108, D_8014F110, D_8014F118, D_8014F120;
extern u8 D_80145580[], D_801455A0[], D_801455CC[], D_801455F8[], D_8014560C[], D_80145620[];
void func_800F2968(s32);
void func_800FCEB4(s32);
void func_800FCFA4(void *);
s32 func_8012E040(s32);

void func_800F6D30(void) {
    s32 chance;

    chance = D_80145648[D_8016B9E1] * D_80145634[D_8016B93C];
    if (D_80159618->unk8 == D_8016B8E8->unk9E) {
        if ((D_80159618->unk78 & 0x40) && func_8012E040(D_8015A6F0->unk20) && D_8015A6F0->unk60 < D_8014F108) {
            if (func_8012E040(chance)) {
                func_800FCEB4(0x2A);
            } else {
                func_800FCEB4(0x15);
            }
        } else if (D_8015A6F0->unk60 > D_8014F110) {
            if (func_8012E040(0x12C)) {
                func_800F2968(2);
            } else {
                func_800FCFA4(D_80145580);
            }
        } else if (D_8015A6F0->unk60 > D_8014F118) {
            if (func_8012E040(chance)) {
                func_800FCFA4(D_801455CC);
            } else {
                func_800FCFA4(D_801455A0);
            }
        } else {
            chance = D_8015A6F0->unk20;
            chance += D_8015A6F0->unk3E;
            chance = chance * D_8014F120 * D_80145634[D_8016B93C];
            switch (D_8015A6F0->unk1C) {
            case 5:
            case 6:
                if ((D_80159618->unkE9 & 8) && D_8015A6F0->unk4C - D_8015A6F0->unk3C >= 0x29) {
                    func_800FCFA4(D_80145620);
                    return;
                }
                break;
            }
            if (func_8012E040(chance * D_80145648[D_8016B9E1])) {
                func_800FCFA4(D_8014560C);
            } else {
                func_800FCFA4(D_801455F8);
            }
        }
    }
}
