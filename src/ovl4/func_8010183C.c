#include "common.h"

typedef struct { char pad0[0x78]; s32 unk78; char pad7C[0x22]; s16 unk9E; char padA0[0x49]; u8 unkE9; } Obj8016B8E8;
typedef struct { char pad0[0x82]; u16 unk82; } State8015A6F0;
void func_800FCEB4(s32);
s32 func_8012E040(s32);
extern s8 D_8009FDEC[];
extern s32 D_800A9950;
extern s16 D_80145E40[];
extern s16 D_80145E4C[];
extern f64 D_8014FDA8;
extern f64 D_8014FDB0;
extern Obj8016B8E8 *D_80159618;
extern s32 D_80159628;
#ifdef TARGET_PC
/* PC: D_8015967C is inside the object at D_80159674. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern f32 D_80159674[3];
#define D_8015967C D_80159674[2]
#else
extern f32 D_8015967C;
#endif
extern State8015A6F0 *D_8015A6F0;
extern s8 D_8016B718[];
extern Obj8016B8E8 *D_8016B8E8;
extern s8 D_8016B9E0;

s32 func_8010183C(void) {
    s32 x;

    if (D_8016B8E8->unk78 & 0x780) {
        return 0;
    }
    if (D_800A9950 & 0x400) {
        return 0;
    }
    if (D_8015A6F0->unk82 & 1) {
        if (D_8015967C > D_8014FDA8) {
            return 0;
        }
        x = 0;
        if (!(D_8016B8E8->unkE9 & 0x10) && !(D_80159618->unkE9 & 0x10)) {
            x = 0x3E8;
        } else if (D_8016B718[D_8016B8E8->unk9E] == 0 && D_8009FDEC[0x80] != 1) {
            if (D_800A9950 & 0x4000) {
                x = D_80145E40[D_8016B9E0] + 0x96;
            } else {
                x = D_80145E40[D_8016B9E0];
            }
        }
        if (func_8012E040(x)) {
            func_800FCEB4(0x66);
            return 1;
        }
    }
    if (!(D_8015A6F0->unk82 & 0x100)) {
        return 0;
    }
    if (D_80159628 >= 0xA) {
        return 0;
    }
    if (!(D_8016B8E8->unkE9 & 0x10) && !(D_80159618->unkE9 & 0x10)) {
        return 0;
    }
    if (D_8015967C > D_8014FDB0) {
        return 0;
    }
    if (D_800A9950 & 0x4000) {
        x = D_80145E4C[D_8016B9E0] / 2;
    } else {
        x = D_80145E4C[D_8016B9E0];
    }
    if (func_8012E040(x) || D_8016B718[D_8016B8E8->unk9E]) {
        func_800FCEB4(0x67);
        return 1;
    }
    return 0;
}
