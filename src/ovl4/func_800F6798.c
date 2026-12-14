#include "common.h"

typedef struct { char p0[0x42]; s16 h42; char p44[4]; s32 f48; char p4C[4]; s16 h50; char p52[2]; s16 h54; } S;
typedef struct { char p0[0x38]; s32 f38; } Sub2E4;
typedef struct { char p0[0xE9]; u8 bE9; char pEA[0x1FA]; SLOT_OF(Sub2E4) f2E4; } E;
void func_800FCEB4(s32);
f32 func_8012E0F0(f32);
extern f64 D_8014F0A8, D_8014F0B0, D_8014F0B8, D_8014F0C0, D_8014F0C8, D_8014F0D0, D_8014F0D8, D_8014F0E0, D_8014F0E8, D_8014F0F0;
#ifdef TARGET_PC
/* PC: D_80159678 is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_80159674 D_80159674[0]
#define D_80159678 (&D_80159674)[1]
#else
extern f32 D_80159674;
extern f32 D_80159678;
#endif
extern S *D_8015A6F0;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern E *D_8016B8E8;
#ifdef TARGET_PC
/* PC: these names are inside the object at D_8016B9C0. Variables of their own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_8016B9C0[3];
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C4 (&D_8016B9C0)[1]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_8016B9C0;
extern f32 D_8016B9C4;
extern f32 D_8016B9C8;
#endif

s32 func_800F6798(s16 arg0) {
    f32 d;
    f64 lim;

    if ((D_8016B8E8->bE9 & 0x10) && (D_80162A80 & 1) && D_8016B594 < 4) {
        return 0;
    }
    if (D_8016B9C8 > D_8014F0A8) {
        return 0;
    }
    arg0 = D_8015A6F0->h42;
    if (arg0 == D_8015A6F0->h54) {
        if (arg0 & 1) {
            d = func_8012E0F0(D_80159678 - D_8016B9C4);
        } else {
            d = func_8012E0F0(D_80159674 - D_8016B9C0);
        }
        switch (D_8015A6F0->f48) {
        case 0xF:
        case 0x10:
        case 0x13:
            if (d > D_8014F0B0) {
                if (d * D_8014F0B8 < D_8015A6F0->h50 && (SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x10000)) {
                    func_800FCEB4(0x58);
                    return 1;
                }
            } else if (d < D_8014F0C0 && (SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x8000)) {
                lim = D_8014F0C8;
                if (func_8012E0F0(D_8016B9C0) < lim || func_8012E0F0(D_8016B9C4) < lim) {
                    func_800FCEB4(0x57);
                    return 1;
                }
            }
            if (d * D_8014F0D0 < D_8015A6F0->h50) {
                if (!(SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x8000)) {
                    return 0;
                }
                lim = D_8014F0F0;
                if (func_8012E0F0(D_8016B9C0) < lim || func_8012E0F0(D_8016B9C4) < lim) {
                    func_800FCEB4(0x57);
                    return 1;
                }
            }
            break;
        default:
            if (d > D_8014F0D8) {
                if (SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x10000) {
                    func_800FCEB4(0x58);
                    return 1;
                }
            } else if (d < D_8014F0E0) {
                if (!(SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x8000)) {
                    return 0;
                }
                lim = D_8014F0E8;
                if (func_8012E0F0(D_8016B9C0) < lim || func_8012E0F0(D_8016B9C4) < lim) {
                    func_800FCEB4(0x57);
                    return 1;
                }
            }
            if (!(SLOT_PTR(Sub2E4, D_8016B8E8->f2E4)->f38 & 0x8000)) {
                return 0;
            }
            lim = D_8014F0F0;
            if (func_8012E0F0(D_8016B9C0) < lim || func_8012E0F0(D_8016B9C4) < lim) {
                func_800FCEB4(0x57);
                return 1;
            }
            break;
        }
    }
    return 0;
}
