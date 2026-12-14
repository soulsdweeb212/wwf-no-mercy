#include "common.h"

typedef struct SA {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[6];
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[0x18];
    s16 unk40;
    s16 unk42;
    char pad44[0xE];
    s16 unk52;
    s16 unk54;
    char pad56[0x46];
    s32 unk9C;
} SA;
typedef struct SB {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x9A];
    s16 unkB2;
    char padB4[0x58];
    s32 unk10C;
} SB;
extern SA *D_8015A6F0;
extern SB *D_8016B8E8;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_8015967C (&D_80159674)[2]
#else
extern f32 D_80159674;
extern f32 D_8015967C;
#endif
extern f64 D_80150648;
extern f64 D_80150650;
extern f64 D_80150658;
#ifdef TARGET_PC
/* PC: D_80145F60 is inside the object at D_80145F38. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80145F38[];
#define D_80145F60 ((u16 *)(D_80145F38 + 0x28))
#else
extern u16 D_80145F60[];
#endif
extern u16 D_80145F70[];
extern s32 D_8014D1D8[];
extern s32 D_8014D1F8[];
extern u16 D_8014D218[];
extern u16 D_8014D258[];
s32 func_8012E1CC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C and func_8012ED34 */
s32 func_8012ED34(f32, f32);
f32 func_8012ED0C(f32, f32);
#endif
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_80101BDC(void);
void func_800FCEB4(s32);

void func_8010B8F8(void) {
    f32 *p;
    s32 a;
    s32 b;
    f32 d;

    a = func_8012E1CC(D_8016B8E8->unk10C);
    p = &D_80159674;
    b = func_8012E1CC(func_8012ED34(*p, D_8015967C));
    d = func_8012ED0C(*p, D_8015967C);
    if (D_8016B8E8->unk14 != 0x51) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->unk4) {
    case 0:
        if (d < D_80150648) {
            D_8015A6F0->unk4 = 2;
            return;
        }
        if (a == b) {
            D_8015A6F0->unk4 = 2;
            return;
        }
        if (b & 1) {
            D_8015A6F0->unk9C = 0;
        } else {
            D_8015A6F0->unk9C = 1;
        }
        D_8015A6F0->unk4 = 1;
        break;
    case 1:
        if (d < D_80150650) {
            D_8015A6F0->unk4++;
            break;
        }
        if (a == b) {
            D_8015A6F0->unk4++;
            break;
        }
        if ((a ^ 4) == b) {
            if (D_8015A6F0->unk9C) {
                D_8015A6F0->unkC = D_80145F70[b];
            } else {
                D_8015A6F0->unkC = D_80145F60[b];
            }
            return;
        }
        if (D_8015A6F0->unk42 != D_8015A6F0->unk54 && D_8015A6F0->unk40 != D_8015A6F0->unk52) {
            D_8015A6F0->unk4 = D_8015A6F0->unk4 + 1;
            return;
        }
        if (func_8012E0DC(func_8012E294(D_8014D1F8[D_8015A6F0->unk40], D_8016B8E8->unk10C)) < 0x200) {
            D_8015A6F0->unk4++;
            break;
        }
        if (func_8012E0DC(func_8012E294(D_8014D1D8[D_8015A6F0->unk42], D_8016B8E8->unk10C)) < 0x200) {
            D_8015A6F0->unk4++;
            break;
        }
        D_8015A6F0->unkC = D_8015A6F0->unk10 = D_8014D258[func_8012E1CC(func_8012E13C(func_8012ED34(D_80159674, D_8015967C), 0x800))];
        D_8015A6F0->unk18 = 0xA;
        D_8015A6F0->unk4 = 6;
        break;
    case 2:
        D_8015A6F0->unk10 = D_8014D258[a];
        D_8015A6F0->unk4++;
        break;
    case 3:
        if (D_8016B8E8->unkB2 < 0x1F) {
            D_8015A6F0->unk4++;
            break;
        }
        if (func_8012ED0C(D_80159674, D_8015967C) < D_80150658) {
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            return;
        }
        D_8015A6F0->unk4++;
        break;
    case 4:
        D_8015A6F0->unkC = D_8015A6F0->unk10 = D_8014D218[func_80101BDC()] | 4;
        D_8015A6F0->unk4++;
        break;
    case 5:
        if (D_8015A6F0->unk24 == 0xD) {
            D_8015A6F0->unkC = D_8015A6F0->unkE = D_8015A6F0->unk10;
            return;
        }
        func_800FCEB4(0);
        break;
    case 6:
        D_8015A6F0->unkC = D_8015A6F0->unk10;
        if (--D_8015A6F0->unk18 < 0) {
            D_8015A6F0->unk4 = 1;
        }
        break;
    }
}
