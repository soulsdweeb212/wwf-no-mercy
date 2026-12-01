#include "common.h"

typedef struct S6F0 {
    s32 unk0;
    s32 state;
    char pad8[4];
    u16 unkC;
    char padE[0x16];
    s32 unk24;
    char pad28[0x5E];
    u16 unk86;
} S6F0;

typedef struct Q358 {
    char pad0[0x80];
    u16 unk80;
    char pad82[8];
    u16 unk8A;
} Q358;

extern S6F0 *D_8015A6F0;
extern Q358 *D_80159618;
void func_800FCEB4(s32);

void func_80107854(void)
{
    s32 v;
    u16 m;

    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->unk86 = 0;
        switch (D_8015A6F0->unk0) {
        case 0x49:
        case 0x4B:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->state++;
            } else {
                D_8015A6F0->state = 3;
            }
            break;
        case 0x4A:
        case 0x4C:
            if (D_80159618->unk8A & 1) {
                D_8015A6F0->state = 3;
            } else {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->state++;
            }
            break;
        }
        break;
    case 1:
        if (D_8015A6F0->unk24 == 0x35) {
            D_8015A6F0->state++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 1:
            D_8015A6F0->state++;
            break;
        case 0x2F:
        case 0x35:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 3:
        m = D_80159618->unk80;
        if (!(m & 8)) {
            func_800FCEB4(0);
            break;
        }
        v = D_8015A6F0->unk0;
        if (v < 0x49) break;
        if (v < 0x4B) {
            D_8015A6F0->state++;
            break;
        }
        if (v >= 0x4D) break;
        if (!(m & 0x10)) {
            D_8015A6F0->unk86 = v;
            func_800FCEB4(0x14);
            break;
        }
        D_8015A6F0->state++;
        break;
    case 4:
        if (D_80159618->unk80 & 8) {
            D_8015A6F0->unkC = 0x4000;
            D_8015A6F0->state++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 5:
        if (D_8015A6F0->unk24 != 9) {
            func_800FCEB4(0);
        }
        break;
    }
}
