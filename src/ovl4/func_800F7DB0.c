#include "common.h"

typedef struct SA {
    char pad0[0x20];
    s32 unk20;
    char pad24[0x24];
    s32 unk48;
    char pad4C[6];
    s16 unk52;
    char pad54[0xC];
    f32 unk60;
    char pad64[0x1E];
    u16 unk82;
} SA;
typedef struct SC { char pad0[0x15]; u8 unk15; } SC;
typedef struct SB {
    char pad0[0x9E];
    u16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    char padEA[4];
    u8 unkEE;
    char padEF[0x1F5];
    SLOT_OF(SC) unk2E4;
} SB;
extern SA *D_8015A6F0;
extern SA *D_8016B720;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern f64 D_8014F1E0;
extern f64 D_8014F1E8;
extern f64 D_8014F1F0;
extern s32 D_8016B930;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s8 D_8016B9CE;
extern s16 D_801457A8[];
extern s16 D_801457B0[];
extern s32 D_80145794;
s32 func_8012E040(s32);
s32 func_800F87A8(void);
void func_800F2968(s32);
void func_800FCEB4(s32);
void func_800FCFA4(s32 *);

s32 func_800F7DB0(void) {
    s32 a;
    s32 f;

    if (D_8015A6F0->unk60 > D_8014F1E0) {
        if (D_8015A6F0->unk60 > D_8014F1E8) {
            if (func_8012E040(D_801457B0[D_8016B9CE])) {
                func_800FCEB4(0x31);
                return 1;
            }
        }
        if ((u32)(D_8015A6F0->unk48 - 0xF) < 2 || D_8015A6F0->unk48 == 0x13) {
            if (func_8012E040(D_801457A8[(s8)((s8)SLOT_PTR(SC, D_8016B8E8->unk2E4)->unk15 / 3)])) {
                a = 0x28;
            } else {
                a = 0x30;
            }
            func_800FCEB4(a);
            return 1;
        }
        if (D_8016B8E8->unkEE & 6) {
            if (func_8012E040(D_801457A8[(s8)((s8)SLOT_PTR(SC, D_8016B8E8->unk2E4)->unk15 / 3)])) {
                a = 0x28;
            } else {
                a = 0x30;
            }
            func_800FCEB4(a);
            return 1;
        }
        if (D_8016B930 > 0 && (D_80097EC0 & 0x2000) && !(D_800A9950 & 0x40) && (D_8015A6F0->unk82 & 1)
            && (D_8016B720->unk82 & 2) && (D_8016B8E8->unkE9 & 0x10) && (D_80159618->unkE9 & 0x10)) {
            f = D_80159618->unk9E & 2;
            f = !f;
            if (D_8015A6F0->unk52 == f * 2 && func_8012E040(D_8015A6F0->unk20)
                && func_8012E040(D_801457A8[(s8)((s8)SLOT_PTR(SC, D_8016B8E8->unk2E4)->unk15 / 3)] + 0x1C2)) {
                if (!func_8012E040(0x2EE)) {
                    func_800FCEB4(0x28);
                    return 1;
                }
                func_800F2968(1);
                return 1;
            }
        }
        if (func_800F87A8()) {
            return 1;
        }
        if (D_80159618->unkEE & 4) {
            func_800FCEB4(0x29);
            return 1;
        }
        if (D_8015A6F0->unk60 > D_8014F1F0 && (D_8015A6F0->unk82 & 1)
            && func_8012E040((s16)(D_801457A8[(s8)((s8)SLOT_PTR(SC, D_8016B8E8->unk2E4)->unk15 / 3)] / 5))) {
            func_800FCEB4(0x28);
            return 1;
        }
        func_800FCFA4(&D_80145794);
        return 1;
    }
    return 0;
}
