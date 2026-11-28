#include "common.h"

typedef struct A {
    s32 id;
    s32 state;
    u8 pad8[4];
    u16 unkC;
    u16 unkE;
} A;
typedef struct B {
    u8 pad[0x14];
    s32 unk14;
    u8 pad18[0x4C];
    s32 unk64;
} B;
extern A *D_8015A6F0;
extern B *D_80159618;
extern B *D_8016B8E8;
extern u16 D_8014D218[];
void func_800FCEB4(s32);

void func_8010BCC4(void) {
    A *a = D_8015A6F0;
    switch (a->state) {
    case 0:
        a->unkE = 4;
        a->unkC = D_8014D218[D_80159618->unk64] | 4;
        a->state++;
        break;
    case 1:
        switch (D_8016B8E8->unk14) {
        case 3:
            if (a->id == 0x79) {
                a->unkE = 8;
                a->unkC = 8;
            }
            if (D_8015A6F0->id == 0x7A) {
                D_8015A6F0->unkE = 1;
                D_8015A6F0->unkC = 1;
            }
            break;
        case 4:
            a->state = 2;
            break;
        case 0x6E:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        if (D_8016B8E8->unk14 == 3) {
            a->unkE = 0xF00;
        } else if (D_8016B8E8->unk14 != 4) {
            func_800FCEB4(0);
        }
        break;
    }
}
