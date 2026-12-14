#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
} StateA6F0;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[0x4C];
    s32 unk64;
} Man;
extern u16 D_8014D218[];
extern Man *D_80159618;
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
extern StateA6F0 *D_8015A6F0;
extern Man *D_8016B8E8;
void func_800FCEB4(s32);

void func_8010BE00(void) {
    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8016B8E8->unk14 == 1) {
            switch (D_80159618->unk64) {
            case 0:
            case 2:
                if (D_80159674 > 180.0) {
                    D_8015A6F0->unkC = 0x200;
                    return;
                }
                if (D_80159674 < -180.0) {
                    D_8015A6F0->unkC = 0x100;
                    return;
                }
                break;
            case 1:
            case 3:
                if (D_8015967C > 180.0) {
                    D_8015A6F0->unkC = 0x400;
                    return;
                }
                if (D_8015967C < -180.0) {
                    D_8015A6F0->unkC = 0x800;
                    return;
                }
                break;
            default:
                return;
            }
            D_8015A6F0->unk4++;
            return;
        }
        break;
    case 1:
        switch (D_8016B8E8->unk14) {
        case 1:
            D_8015A6F0->unkE = 1;
            D_8015A6F0->unkC = D_8014D218[D_80159618->unk64] | 1;
            return;
        case 0xC8:
            return;
        }
        break;
    default:
        return;
    }
    func_800FCEB4(0);
}
