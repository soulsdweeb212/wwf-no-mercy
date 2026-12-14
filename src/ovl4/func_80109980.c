#include "common.h"

typedef struct S6F0 {
    char pad0[4];
    s32 state;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0x12];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
} S6F0;

typedef struct Q358 {
    char pad0[0x98];
    u16 unk98;
} Q358;

extern S6F0 *D_8015A6F0;
extern Q358 *D_8016B8E8;
extern Q358 *D_80159618;
extern s32 D_80097EC0;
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

void func_80109980(void)
{
    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42];
        D_8015A6F0->state++;
        break;
    case 1:
        if (D_8015A6F0->unk24 != 0xD) {
            func_800FCEB4(0);
            break;
        }
        if (D_8016B8E8->unk98 & D_8015A6F0->unk10) {
            D_8015A6F0->state = 2;
        } else if (D_80159618->unk98 & D_8015A6F0->unk10) {
            switch (D_8015A6F0->unk42) {
            case 0:
            case 2:
                if (D_80159674 > D_8016B9C0) {
                    D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42] | 0x100;
                } else {
                    D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42] | 0x200;
                }
                break;
            case 1:
            case 3:
                if (D_8015967C > D_8016B9C8) {
                    D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42] | 0x800;
                } else {
                    D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42] | 0x400;
                }
                break;
            }
        } else {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 0xD:
            D_8015A6F0->unkC = D_8014D218[D_8015A6F0->unk42];
            if (D_80097EC0 & 0x10000) {
                D_8015A6F0->unkE = 1;
            } else {
                D_8015A6F0->unkE = 8;
            }
            break;
        case 0x1C:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
