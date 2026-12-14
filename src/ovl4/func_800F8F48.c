#include "common.h"

typedef struct { char p0[0x24F8]; s32 f24F8; } Sub88;
typedef struct { char p0[0x20]; s32 f20; char p24[0x28]; s16 h4C; s16 h4E; char p50[0x38]; SLOT_OF(Sub88) f88; } S;
typedef struct { char p0[0x3C]; u16 h3C; } Sub2E4;
typedef struct { char p0[0x82]; u16 h82; char p84[0x1A]; s16 h9E; char pA0[0x10]; s16 hB0; char pB2[0x3C]; u8 bEE; char pEF[0x1F5]; SLOT_OF(Sub2E4) f2E4; } E;
s32 func_800F9288(void);
void func_800F96CC(s32);
s32 func_800F9894(s32);
void func_800F9A70(s32);
s32 func_800F9C6C(void);
void func_800FCEB4(s32);
s32 func_8012DFF4(void);
s32 func_8012E040(s32);
extern S *D_8015A6F0;
extern s8 D_8015A6F4;
extern s8 D_80162A78;
extern E *D_8016B8E8;

void func_800F8F48(void) {
    s32 s0;
    s32 x;

    if (func_8012E040(D_8015A6F0->f20)) {
        if (D_8015A6F0->h4C >= 0x64) {
            if (func_8012E040(0x190)) {
                s0 = D_80162A78;
            } else {
                s0 = func_8012DFF4() % 4;
            }
        }
        if (D_8015A6F0->h4C < 0x64) {
            if (func_8012E040(0x190)) {
                s0 = D_8015A6F4;
            } else {
                s0 = func_8012DFF4() % 4;
            }
        }
        if (D_8016B8E8->h82 & 4) {
            if (s0 == 2) {
                switch (func_8012DFF4() % 3) {
                case 0:
                    s0 = 0;
                    break;
                case 1:
                    s0 = 1;
                    break;
                case 2:
                    s0 = 3;
                    break;
                }
            }
        }
        if (D_8016B8E8->bEE & 4) {
            if (D_8015A6F0->h4E < 0xA && s0 == 1 && D_8016B8E8->hB0 < 0x5A) {
                if (func_8012E040(0x64)) {
                    func_800FCEB4(0x17);
                    return;
                }
                if (func_8012E040(0x12C) && func_800F9894(D_8016B8E8->h9E)) {
                    return;
                }
            }
            if (D_8016B8E8->hB0 < 0x96 && func_800F9288()) {
                return;
            }
            if (D_8016B8E8->hB0 >= 0x12D && s0 == 2 && (SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->h3C & 0x400)) {
                x = 0xC8;
                if (SLOT_PTR(Sub88, D_8015A6F0->f88)->f24F8 & 0x8000) {
                    x = 0x1C2;
                }
                if (func_8012E040(x)) {
                    func_800FCEB4(0x41);
                    return;
                }
            }
            if (func_800F9C6C()) {
                return;
            }
        }
        if (func_800F9288()) {
            return;
        }
        switch (s0) {
        case 0:
            func_800F96CC(D_8016B8E8->h9E);
            break;
        case 1:
            func_800F9894(D_8016B8E8->h9E);
            break;
        case 2:
            func_800F9A70(D_8016B8E8->h9E);
            break;
        case 3:
            func_800F9C6C();
            break;
        }
    }
}
