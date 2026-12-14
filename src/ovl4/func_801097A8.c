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
    char pad28[0x18];
    s16 unk40;
    s16 unk42;
    char pad44[4];
    s32 unk48;
    char pad4C[0x14];
    f32 unk60;
} S6F0;

typedef struct Skill {
    char pad0[6];
    s8 unk6;
} Skill;

typedef struct Q358 {
    char pad0[0x82];
    u16 unk82;
    char pad84[0x6B];
    u8 unkEF;
    char padF0[0x1F4];
    SLOT_OF(Skill) unk2E4;
} Q358;

extern S6F0 *D_8015A6F0;
extern Q358 *D_8016B8E8;
extern Q358 *D_80159618;
extern s32 D_800A9950;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern s16 D_80145F10[];
extern u16 D_8014D218[];
void func_800FCEB4(s32);
s32 func_8012E040(s32);

void func_801097A8(void)
{
    s32 v;

    if (D_800A9950 & 0x2000) {
        func_800FCEB4(0);
        return;
    }
    switch (D_8015A6F0->state) {
    case 0:
        D_8015A6F0->unk10 = D_8014D218[D_8015A6F0->unk42];
        D_8015A6F0->state++;
        break;
    case 1:
        switch (D_8015A6F0->unk24) {
        case 1:
            if ((u32)(D_8015A6F0->unk48 - 0x19) < 2) {
                func_800FCEB4(0);
                break;
            }
            if ((D_80159618->unk82 & 4) && D_8015A6F0->unk60 < 200.0) {
                func_800FCEB4(0);
                break;
            }
            if (D_8015967C > 560.0) {
                v = D_8015A6F0->unk40;
                if (v >= 0) {
                    if (v < 2) {
                        D_8015A6F0->unk10 = 0x100;
                    } else if (v < 4) {
                        D_8015A6F0->unk10 = 0x200;
                    }
                }
            }
            D_8015A6F0->unkE = 2;
            D_8015A6F0->unkC = D_8015A6F0->unk10;
            break;
        case 0x32:
            D_8015A6F0->state = 2;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        switch (D_8015A6F0->unk24) {
        case 1:
            if (!(D_8016B8E8->unkEF & 1) && func_8012E040(D_80145F10[SLOT_PTR(Skill, D_8016B8E8->unk2E4)->unk6])) {
                D_8015A6F0->state = 1;
            } else {
                func_800FCEB4(0);
            }
            break;
        case 0x32:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
