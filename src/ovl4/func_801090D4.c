#include "common.h"

typedef struct S6F0 {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 unkC;
    char padE[0x30];
    s16 unk3E;
    char pad40[0x20];
    f32 unk60;
} S6F0;

typedef struct R618 {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x8C];
    s16 unkA4;
    char padA6[0x24A];
    u8 unk2F0;
} R618;

extern S6F0 *D_8015A6F0;
extern R618 *D_80159618;
extern s16 D_80145F08[];
extern s8 D_8016B590;
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_801090D4(void)
{
    switch (D_8015A6F0->state) {
    case 0:
        switch (D_80159618->unk14) {
        case 3:
            if (D_8015A6F0->unk60 < 250.0) {
                if (func_8012E040(300)) {
                    func_800FCEB4(6);
                } else if (func_8012E040(D_80145F08[D_8016B590] + (s32)(D_8015A6F0->unk3E * 2.0))) {
                    D_8015A6F0->state++;
                } else {
                    func_800FCEB4(0x2C);
                }
            }
            break;
        case 8:
            if (func_8012E040(D_80145F08[D_8016B590])) {
                D_8015A6F0->state++;
            }
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 1:
        switch (D_80159618->unk14) {
        case 3:
            break;
        case 8:
            if (D_80159618->unk2F0 - D_80159618->unkA4 - 1 <= 0) {
                D_8015A6F0->unkC = 0x10;
            }
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
