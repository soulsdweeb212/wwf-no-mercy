#include "common.h"

typedef struct S6F0 {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    char pad10[0x14];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
    char pad44[4];
    s32 unk48;
    char pad4C[8];
    s16 unk54;
} S6F0;

typedef struct Q358 {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x68];
    u16 unk80;
    u16 unk82;
} Q358;

extern S6F0 *D_8015A6F0;
extern Q358 *D_8016B8E8;
extern Q358 *D_80159618;
#ifdef TARGET_PC
/* PC: these names are inside the objects at D_80159674 and D_8016B9C0. Variables of their own would be other
 * memory, and the compiler takes two names for two objects, so the PC goes through those objects. */
extern f32 D_80159674[3];
extern f32 D_8016B9C0[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif
extern u16 D_8014D218[];
void func_800FCEB4(s32);

void func_8010838C(void)
{
    f32 a;
    f32 b;
    f32 d;

    if (D_8015A6F0->unk42 != D_8015A6F0->unk54) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->unk42) {
    case 0:
    case 2:
        a = D_80159674;
        b = D_8016B9C0;
        break;
    case 1:
    case 3:
        a = D_8015967C;
        b = D_8016B9C8;
        break;
    default:
        func_800FCEB4(0);
        return;
    }
    d = func_8012E0F0(a - b);
    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->state = 1;
        break;
    case 1:
        if (D_8016B8E8->unk14 != 1) {
            func_800FCEB4(0);
            break;
        }
        if (d < 30.0) {
            D_8015A6F0->state = 2;
            break;
        }
        switch (D_8015A6F0->unk42) {
        case 0:
        case 2:
            if (a > b) {
                D_8015A6F0->unkC = 0x200;
            } else {
                D_8015A6F0->unkC = 0x100;
            }
            break;
        case 1:
        case 3:
            if (a > b) {
                D_8015A6F0->unkC = 0x400;
            } else {
                D_8015A6F0->unkC = 0x800;
            }
            break;
        }
        break;
    case 2:
        if (D_80159618->unk80 & 1) {
            break;
        }
        if (D_8015A6F0->unk48 != 0x30 && (D_8016B8E8->unk82 & 2)) {
            D_8015A6F0->unkE = 0x8000;
            D_8015A6F0->unkC = D_8014D218[D_8015A6F0->unk54];
            D_8015A6F0->state++;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 3:
        if (D_8015A6F0->unk24 != 0x1A) {
            func_800FCEB4(0);
        }
        break;
    }
}
