#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    char pad12[0x30];
    s16 unk42;
} StateA6F0;
typedef struct {
    char pad0[0x14];
    s32 unk14;
    char pad18[0xD6];
    u8 unkEE;
} SB8E8;
typedef struct {
    char pad0[0x64];
    s32 unk64;
} S9618;
extern StateA6F0 *D_8015A6F0;
extern S9618 *D_80159618;
extern SB8E8 *D_8016B8E8;
extern u16 D_8014D218[];
extern f64 D_80150680;
extern f64 D_80150688;
extern f64 D_80150690;
extern f64 D_80150698;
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
void func_800FCEB4(s32);

void func_8010C188(void) {
    StateA6F0 *p = D_8015A6F0;
    s8 x;

    switch (p->unk4) {
    case 0:
        switch (p->unk0) {
        case 0x7F:
            if (D_8016B8E8->unkEE & 2) {
                func_800FCEB4(0x32);
                return;
            }
            p->unk10 = D_8014D218[p->unk42];
            p->unk4 = 1;
            break;
        case 0x80:
            if (D_8016B8E8->unkEE & 2) {
                func_800FCEB4(0x32);
                return;
            }
            p->unk10 = D_8014D218[D_80159618->unk64];
            p->unk4 = 1;
            break;
        case 0x81:
            p->unk10 = 0x800;
            p->unk4 = 2;
            break;
        }
        break;
    case 1:
        switch (p->unk0) {
        case 0x7F:
            x = p->unk42;
            break;
        case 0x80:
            x = D_80159618->unk64;
            break;
        default:
            func_800FCEB4(0);
            return;
        }
        if (D_8016B8E8->unk14 != 1) {
            func_800FCEB4(0);
            return;
        }
        switch (x) {
        case 0:
        case 2:
            if (D_80159674 > D_80150680) {
                D_8015A6F0->unkC = 0x200;
                return;
            }
            if (D_80159674 < D_80150688) {
                D_8015A6F0->unkC = 0x100;
                return;
            }
            D_8015A6F0->unk4++;
            break;
        case 1:
        case 3:
            if (D_8015967C > D_80150690) {
                D_8015A6F0->unkC = 0x400;
                return;
            }
            if (D_8015967C < D_80150698) {
                D_8015A6F0->unkC = 0x800;
                return;
            }
            D_8015A6F0->unk4++;
            break;
        }
        break;
    case 2:
        if (D_8016B8E8->unk14 == 1) {
            p->unkE = 8;
            p->unkC = p->unk10;
        } else {
            func_800FCEB4(0);
        }
        break;
    }
}
