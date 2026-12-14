#include "common.h"

typedef struct { char pad0[4]; s32 unk4; char pad8[4]; u16 unkC; char padE[2]; u16 unk10; char pad12[6]; s32 unk18; char pad1C[8]; s32 unk24; char pad28[0x38]; f32 unk60; } State8015A6F0;
typedef struct { char pad0[0x14]; s32 unk14; s32 unk18; char pad1C[0x6A]; u16 unk86; char pad88[0x16]; s16 unk9E; } Obj8016B8E8;
typedef struct { s16 unk0; char pad2[0x12]; } Tbl14;
void func_800FCEB4(s32);
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E1E4 */
s32 func_8012E1E4(void *, void *);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(void *, void *);
#endif
#ifdef TARGET_PC
/* PC: D_8014521E is inside the object at D_8014521C. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_8014521C[];
#define D_8014521E ((Tbl14 *)(D_8014521C + 0x2))
#else
extern Tbl14 D_8014521E[];
#endif
extern u16 D_8014D258[];
extern f64 D_801503E8;
extern char D_80159674[];
extern State8015A6F0 *D_8015A6F0;
extern Obj8016B8E8 *D_8016B8E8;
extern char *D_8016B92C;
extern char D_8016B9C0[];

void func_8010711C(void) {
    s32 temp;

    switch (D_8015A6F0->unk4) {
    case 0:
        D_8015A6F0->unkC = 4;
        if (D_8014521E[D_8016B8E8->unk9E].unk0 == 0x76) {
            D_8015A6F0->unkC = D_8015A6F0->unk10 | 4;
        }
        D_8015A6F0->unk4++;
        return;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8016B8E8->unk18 == 2 && D_8015A6F0->unk60 < D_801503E8) {
                D_8015A6F0->unkC = 0x4000;
                return;
            }
            if (D_8016B8E8->unk86 & 2) {
                temp = func_8012EA9C(D_80159674, D_8016B9C0);
                if (0x800 - func_8012E0DC(func_8012E294(temp, func_8012EA9C(D_80159674, D_8016B92C + 0x120))) < 0xE3) {
                    func_800FCEB4(0x77);
                }
            }
            return;
        case 4:
            func_800FCEB4(0x77);
            return;
        case 1:
            D_8015A6F0->unk10 = D_8014D258[(func_8012E1E4(D_80159674, D_8016B9C0) + 2) & 7];
            D_8015A6F0->unk18 = 0x14;
            D_8015A6F0->unk4++;
            return;
        case 8:
            return;
        }
        func_800FCEB4(0);
        return;
    case 2:
        if (D_8016B8E8->unk14 == 1) {
            if (--D_8015A6F0->unk18 > 0) {
                D_8015A6F0->unkC = D_8015A6F0->unk10;
                return;
            }
        }
        func_800FCEB4(0);
    }
}
