#include "common.h"

typedef struct { int pad0; int state; u16 pad8; u16 padA; u16 unkC; u16 unkE; u16 unk10; u16 pad12; int pad14; int unk18; int pad1C[2]; int unk24; int pad28[8]; int unk48; } S88EC;
extern S88EC *D_8015A6F0;
extern u16 D_8014D218[];
s32 func_800F847C(s32 *);
void func_800FCEB4(s32);
s32 func_80108A34(s32);

void func_801088EC(void) {
    s32 sp10[2];
    S88EC *p = D_8015A6F0;
    switch (p->state) {
    case 0:
        if ((func_800F847C(sp10) << 24) != 0) {
            D_8015A6F0->unk18 = func_80108A34(sp10[1]);
            D_8015A6F0->unk10 = D_8014D218[sp10[0]];
            D_8015A6F0->state++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 1:
        if (p->unk48 == 3) {
            if (p->unk18 <= 0) {
                p->unkC = p->unk10 | 4;
                p->state++;
            } else {
                p->unk18--;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    case 2:
        switch (p->unk24) {
        case 2:
            if (p->unk48 != 3) p->unkE = 0xF00;
            else p->unkE = 0x8000;
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 0x1A:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
