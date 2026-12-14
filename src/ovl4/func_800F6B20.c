#include "common.h"

typedef struct {
    u8 pad0[0x38];
    s32 unk38;
} Unk2E4;

typedef struct {
    u8 pad0[0xE9];
    u8 unkE9;
    u8 padEA[0x2E4 - 0xEA];
    SLOT_OF(Unk2E4) unk2E4;
} Unk8016B8E8;

typedef struct {
    u8 pad0[0x2564];
    s32 unk2564;
    u8 pad2568[0x2588 - 0x2568];
    s32 unk2588;
} Unk88;

typedef struct {
    u8 pad0[0x48];
    s32 unk48;
    u8 pad4C[4];
    s16 unk50;
    u8 pad52[0x88 - 0x52];
    SLOT_OF(Unk88) unk88;
} Unk8015A6F0;

void func_800FCEB4(s32);
f32 func_8012E0F0(f32);
extern f64 D_8014F0F8;
extern f64 D_8014F100;
extern Unk8015A6F0 *D_8015A6F0;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern Unk8016B8E8 *D_8016B8E8;
#ifdef TARGET_PC
/* PC: D_8016B9C8 is inside the object at D_8016B9C0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_8016B9C0[3];
#define D_8016B9C0 D_8016B9C0[0]
#define D_8016B9C8 (&D_8016B9C0)[2]
#else
extern f32 D_8016B9C0;
extern f32 D_8016B9C8;
#endif

s32 func_800F6B20(s32 arg0) {
    Unk8015A6F0 *p;
    f64 lim;

    if ((D_8016B8E8->unkE9 & 0x10) && (D_80162A80 & 1) && D_8016B594 < 4) {
        return 0;
    }
    lim = D_8014F0F8;
    if (!(func_8012E0F0(D_8016B9C0) < lim || func_8012E0F0(D_8016B9C8) < lim)) {
        return 0;
    }
    if (D_8016B9C8 < D_8014F100) {
        switch (arg0) {
        case 0:
            p = D_8015A6F0;
            if (p->unk50 < 0x1F && p->unk48 != 1) {
                return 0;
            }
            if (!(SLOT_PTR(Unk2E4, D_8016B8E8->unk2E4)->unk38 & 0x400)) {
                break;
            }
            if (p->unk48 == 0xF && (SLOT_PTR(Unk88, p->unk88)->unk2588 & 0x2000000)) {
                return 0;
            }
            func_800FCEB4(0x3F);
            return 1;
        case 1:
            p = D_8015A6F0;
            if (p->unk50 < 0x1F && p->unk48 != arg0) {
                return 0;
            }
            if (!(SLOT_PTR(Unk2E4, D_8016B8E8->unk2E4)->unk38 & 0x200)) {
                break;
            }
            if (p->unk48 == 0xF && (SLOT_PTR(Unk88, p->unk88)->unk2564 & 0x2000000)) {
                return 0;
            }
            func_800FCEB4(0x3E);
            return 1;
        case 2:
            if (!(SLOT_PTR(Unk2E4, D_8016B8E8->unk2E4)->unk38 & 0x800)) {
                break;
            }
            func_800FCEB4(0x40);
            return 1;
        default:
            return 0;
        }
    }
    return 0;
}
