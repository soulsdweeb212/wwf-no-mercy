#include "common.h"

typedef struct {
    char pad0[0x268];
    s16 unk268;
    char pad26A[4];
    s16 unk26E;
} Man;

typedef struct {
    char pad0[0x258];
    s32 unk258;
    s32 unk25C;
    s32 unk260;
    s32 unk264;
    char pad268[0x254];
    Man *unk4BC;
    s32 *unk4C0;
    s32 unk4C4;
} Scene;

extern s32 D_8014E0F0;
extern s32 D_8014E0F4;
extern s32 D_8014E0F8;

void func_801076A0_ovl5(Scene *arg0) {
    s32 id;
    s32 kind;

    if (arg0->unk258 == -1) {
        id = 0;
        kind = 2;
    } else if (arg0->unk258 & 0x8000) {
        id = arg0->unk258 & 0x7FFF;
        kind = 1;
    } else {
        id = arg0->unk258;
        kind = 0;
    }
    if (id != D_8014E0F0 || arg0->unk25C != D_8014E0F4 || arg0->unk264 != 0) {
        if (arg0->unk260 > 0) {
            D_8014E0F8 = arg0->unk260 + 1;
        } else {
            D_8014E0F8 = 2;
        }
        D_8014E0F0 = id;
        D_8014E0F4 = arg0->unk25C;
        arg0->unk264 = 0;
    }
    if (D_8014E0F8 > 0) {
        D_8014E0F8--;
        if (D_8014E0F8 == 1 && kind != 2) {
            arg0->unk4BC->unk268 = id;
            arg0->unk4BC->unk26E = arg0->unk25C;
            if (*arg0->unk4C0 == -0x12) {
                arg0->unk4C4 = 0x80;
            } else {
                arg0->unk4C4 = 4;
            }
            if ((u8)kind == 1) {
                *arg0->unk4C0 = -2;
            }
            if ((u8)kind == 0) {
                *arg0->unk4C0 = -2;
            }
            D_8014E0F8 = 0;
        } else {
            arg0->unk4C4 = 0x80;
        }
    }
}
