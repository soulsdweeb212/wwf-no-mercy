#include "common.h"

typedef struct C {
    char pad0[4];
    s32 unk4;
    char pad8[4];
    u16 unkC;
    u16 unkE;
    char pad10[0xC];
    s32 unk1C;
    char pad20[4];
    s32 unk24;
    char pad28[0x78];
    f32 unkA0;
} C;
typedef struct D {
    char pad0[0x10C];
    s32 unk10C;
    char pad110[0x10];
    f32 unk120;
    char pad124[4];
    f32 unk128;
} D;
extern f32 D_80145F80[];
extern C *D_8015A6F0;
extern D *D_8016B8E8;
f32 func_80034EF0(f32);
f32 func_80036460(f32);
void func_800FCEB4(s32);
f32 func_800FD6DC(f32, f32);
f32 func_8012E0F0(f32);
f32 func_8012E158(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED0C */
f32 func_8012ED0C(f32, f32);
#endif

void func_8010C9D8(void) {
    f32 angle;
    f32 r;
    f32 dx;
    f32 dz;

    switch (D_8015A6F0->unk4) {
        default:
            func_800FCEB4(0);
            break;
        case 0:
            D_8015A6F0->unkA0 = func_800FD6DC(20.0f, D_80145F80[D_8015A6F0->unk1C]);
            D_8015A6F0->unk4++;
            break;
        case 1:
            if (D_8015A6F0->unk24 != 1) {
                func_800FCEB4(0);
                break;
            }
            angle = func_8012E158(D_8016B8E8->unk10C);
            r = 80.0f;
            dx = -(D_8016B8E8->unk120 + func_80036460(angle) * r);
            dz = -(D_8016B8E8->unk128 + func_80034EF0(angle) * r);
            if (func_8012ED0C(dx, dz) < D_8015A6F0->unkA0) {
                D_8015A6F0->unk4++;
                break;
            }
            if (func_8012E0F0(dx) > 8.0f) {
                if (dx < 0.0f) {
                    D_8015A6F0->unkC |= 0x200;
                } else {
                    D_8015A6F0->unkC |= 0x100;
                }
            }
            if (func_8012E0F0(dz) > 8.0f) {
                if (dz < 0.0f) {
                    D_8015A6F0->unkC |= 0x400;
                } else {
                    D_8015A6F0->unkC |= 0x800;
                }
            }
            break;
        case 2:
            if (D_8015A6F0->unk24 != 1) {
                func_800FCEB4(0);
                break;
            }
            D_8015A6F0->unkE = 2;
            D_8015A6F0->unkC = 2;
            func_800FCEB4(0);
            break;
    }
}
