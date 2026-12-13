#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Man {
    char pad0[0xEF];
    u8 unkEF;
    char padF0[0x1C];
    s32 unk10C;
} Man;
typedef struct Brain {
    char pad0[0x20];
    s32 unk20;
    char pad24[0x24];
    s32 unk48;
} Brain;

extern s32 D_801453CC[];
extern Man *D_80159618;
extern Vec3 D_80159674;
extern Brain *D_8015A6F0;
extern Vec3 D_8016B9C0;

void func_800FCEB4(s32);
void func_800FCFA4(void *);
s32 func_8012E040(s32);
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C */
s32 func_8012EA9C(Vec3 *, Vec3 *);
#endif

s32 func_800F2B04(void) {
    if ((D_80159618->unkEF & 1) && D_8015A6F0->unk48 == 2 &&
        func_8012E0DC(func_8012E294(func_8012EA9C(&D_8016B9C0, &D_80159674), D_80159618->unk10C)) < 0xAA) {
        if (func_8012E040(D_8015A6F0->unk20) != 0) {
            func_800FCEB4(0x5F);
            return 1;
        }
        func_800FCFA4(D_801453CC);
        return 1;
    }
    return 0;
}
