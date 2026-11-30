#include "common.h"

typedef struct { s8 id; s8 pad[0x15]; } Ent;

void func_80121E68_ovl5(s32);
void func_801221C4_ovl5(s32, Ent *, u8, s32);
void func_80122660_ovl5(s32, s32, s32, Ent *, u8, s32);
void func_80123318_ovl5(s32, u8);
void func_80123E40_ovl5(s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern s32 D_80150500;
extern Ent D_80150508[];
extern u8 D_80150610[2];
extern s32 D_80150638;
extern s32 D_8015063C;
extern s32 D_80150640;

void func_8011F22C_ovl5(void) {
    s32 i;

    func_801221C4_ovl5(D_80150500, D_80150508, D_80150610[0], 4);
    for (i = 0; i < 9; i++) {
        func_80122660_ovl5(i, 0, D_80150500, D_80150508, D_80150610[0], 4);
    }
    func_801409D4_ovl5(0, 0, 0xF, 5, 0, 0);
    func_80121E68_ovl5(0);
    func_80123E40_ovl5(0);
    func_801409D4_ovl5(1, 0x37, 0x12, 5, 0, 1);
    func_80123318_ovl5(0, D_80150610[1]);
    func_801409D4_ovl5(1, 0x28, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x29, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x2B, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x2C, 0x12, 5, 0, 0);
    func_801409D4_ovl5(1, 0x34, 0x12, 5, 0, 1);
    D_80150638 = -1;
    D_8015063C = -1;
    D_80150640 = 4;
}
