#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0x12];
    s32 unk24;
    char pad28[0x1A];
    s16 unk42;
} SA;
typedef struct SB {
    char pad0[0x98];
    u16 unk98;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
extern SB *D_80159618;
extern s32 D_80159628;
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
extern f64 D_80150520;
extern f64 D_80150528;
extern f64 D_80150530;
extern f64 D_80150538;
extern u16 D_8014D220[];
extern u16 D_8014D258[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C and func_8012ED34 */
s32 func_8012ED34(f32, f32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E1CC(s32);
void func_800FCEB4(s32);

void func_80109BCC(void) {
    s32 k;
    u16 t;

    if (D_80159628 < 0xA) {
        switch (D_8015A6F0->unk4) {
        case 0:
            D_8015A6F0->unk10 = D_8014D258[func_8012E1CC(func_8012E13C(func_8012ED34(D_80159674, D_8015967C), 0x800))];
            D_8015A6F0->unk4++;
            return;
        case 1:
            if (D_8015A6F0->unk24 != 0xD) {
                break;
            }
            if (D_8016B8E8->unk98) {
                D_8015A6F0->unk4 = 2;
                return;
            }
            if (D_80159618->unk98) {
                switch (D_8015A6F0->unk42) {
                case 0:
                case 2:
                    if (D_80159674 > D_8016B9C0) {
                        D_8015A6F0->unk10 = D_8014D220[D_8015A6F0->unk42] | 0x100;
                    } else {
                        D_8015A6F0->unk10 = D_8014D220[D_8015A6F0->unk42] | 0x200;
                    }
                    break;
                case 1:
                case 3:
                    if (D_8015967C > D_8016B9C8) {
                        D_8015A6F0->unk10 = D_8014D220[D_8015A6F0->unk42] | 0x800;
                    } else {
                        D_8015A6F0->unk10 = D_8014D220[D_8015A6F0->unk42] | 0x400;
                    }
                    break;
                }
            }
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            return;
        case 2:
            if (D_8015A6F0->unk24 != 0xD) {
                break;
            }
            switch (D_8015A6F0->unk42) {
            case 0:
            case 2:
                if (D_80159674 > D_80150520) {
                    D_8015A6F0->unkC = 0x200;
                    return;
                }
                if (D_80159674 < D_80150528) {
                    D_8015A6F0->unkC = 0x100;
                    return;
                }
                break;
            case 1:
            case 3:
                if (D_8015967C > D_80150530) {
                    D_8015A6F0->unkC = 0x400;
                    return;
                }
                if (D_8015967C < D_80150538) {
                    D_8015A6F0->unkC = 0x800;
                    return;
                }
                break;
            default:
                return;
            }
            D_8015A6F0->unk4++;
            return;
        case 3:
            k = D_8015A6F0->unk24;
            if (k == 0xD) {
                t = D_8014D220[D_8015A6F0->unk42];
                D_8015A6F0->unkE = 8;
                D_8015A6F0->unkC = t;
                return;
            }
            if (k == 0x1C) {
                return;
            }
            break;
        default:
            return;
        }
    }
    func_800FCEB4(0);
}
