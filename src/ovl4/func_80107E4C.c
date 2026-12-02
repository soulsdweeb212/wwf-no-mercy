#include "common.h"

typedef struct SA {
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
    char pad4C[0x18];
    s32 unk64;
    char pad68[0x1E];
    u16 unk86;
} SA;
typedef struct SB {
    char pad0[0x80];
    u16 unk80;
    char pad82[8];
    u16 unk8A;
    char pad8C[0xC];
    u16 unk98;
    char pad9A[0x72];
    s32 unk10C;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern u16 D_8014D258[];
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
s32 func_8012E1CC(s32);
void func_800FCEB4(s32);

void func_80107E4C(void) {
    SA *a;
    SA *a2;
    SA *a3;
    SA *a4;
    s32 r;
    s32 k;

    switch (D_8015A6F0->unk4) {
    case 0:
        a = D_8015A6F0;
        k = a->unk48;
        a->unk18 = 0;
        a->unk86 = 0;
        if (k != 0xF) {
            func_800FCEB4(0);
            return;
        }
        if (D_80159618->unk80 & 0x10) {
            a->unk86 = a->unk0;
            func_800FCEB4(0x16);
            return;
        }
        a->unk4++;
        return;
    case 1:
        switch (D_8015A6F0->unk0) {
        case 0x52:
        case 0x54:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->unk4 = 2;
                return;
            }
            D_8015A6F0->unk4 = 4;
            return;
        case 0x53:
        case 0x55:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->unk4 = 4;
                return;
            }
            D_8015A6F0->unkC = 2;
            D_8015A6F0->unk4 = 2;
            return;
        }
        return;
    case 2:
        a2 = D_8015A6F0;
        if (a2->unk24 == 0x35) {
            a2->unk4++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 3:
        a2 = D_8015A6F0;
        switch (a2->unk24) {
        case 0x2F:
            return;
        case 1:
            a2->unk4++;
            return;
        case 0x35:
            return;
        }
        func_800FCEB4(0);
        return;
    case 4:
        a3 = D_8015A6F0;
        if (a3->unk48 != 0xF) {
            func_800FCEB4(0);
            return;
        }
        if (D_8016B8E8->unk98) {
            if (++a3->unk18 >= 0x10) {
                a3->unkC = 0x8000;
                a3->unk4++;
                return;
            }
        }
        r = func_8012E0DC(func_8012E294(D_8015A6F0->unk64, D_80159618->unk10C));
        switch (D_8015A6F0->unk0) {
        case 0x52:
        case 0x55:
            if (r < 0x31C) {
                D_8015A6F0->unkC = 0x8000;
                D_8015A6F0->unk4++;
                return;
            }
            if (r >= 0x6E4) {
                D_8015A6F0->unkC = 4;
                D_8015A6F0->unk4 = 6;
                return;
            }
            D_8015A6F0->unkC = D_8014D258[(u16)(func_8012E1CC(D_80159618->unk10C) ^ 4)];
            return;
        case 0x53:
        case 0x54:
            a4 = D_8015A6F0;
            if (r >= 0x4E4) {
                a4->unkC = 0x8000;
                a4->unk4++;
                return;
            }
            if (r < 0x11C) {
                a4->unkC = 4;
                a4->unk4 = 6;
                return;
            }
            D_8015A6F0->unkC = D_8014D258[(u16)func_8012E1CC(D_80159618->unk10C)];
            return;
        }
        return;
    case 5:
        if (D_8015A6F0->unk24 == 0x39) {
            return;
        }
        func_800FCEB4(0);
        return;
    case 6:
        a2 = D_8015A6F0;
        switch (a2->unk24) {
        case 1:
        case 2:
            a2->unkC = 4;
            return;
        case 0x2A:
            a2->unk4++;
            return;
        }
        func_800FCEB4(0);
        return;
    case 7:
        a2 = D_8015A6F0;
        switch (a2->unk24) {
        case 1:
            a2->unk4 = 4;
            return;
        case 2:
        case 0x2A:
            return;
        }
        func_800FCEB4(0);
        return;
    }
}
