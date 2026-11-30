#include "common.h"

typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;

typedef struct {
    char pad0[0x18];
    List *unk18;
    char pad1C[0x4A4];
    s32 *unk4C0;
    s32 unk4C4;
} Scene;

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s16 unk0; char name[0x36]; } Ent;

void func_80138FF4_ovl5(void);
void func_8011D1A4_ovl5(s32, s32, s32, s32);
void func_80124148_ovl5(Scene *, s8 *);
void func_8013B0D8_ovl5(s32, s32, s32, s32, s32, s32, char *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_801390A8_ovl5(s32, s32, s32, s32, s32, s32, s16, s16, s32, s32, s32);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
extern Ent D_800A99B4[];
extern s8 D_8015045C[12];
extern s32 D_80150310;
extern s32 D_80150314;
extern s32 D_80150318;
extern s32 D_8016DA2C;

void func_8011929C_ovl5(Scene *arg0) {
    Arg a;
    s32 i;
    s32 x;
    s32 y;

    func_80138FF4_ovl5();
    func_8011D1A4_ovl5(0, 60, 320, 140);
    func_80124148_ovl5(arg0, D_8015045C);
    for (i = 0; i < 12; i++) {
        if (D_8015045C[i] < 0) {
            break;
        }
        x = i % 2 * 120 + 100;
        y = i / 2 * 20 + 80;
        if (i == 0) {
            func_8013B0D8_ovl5(1, 0, x, y, 8, 10, D_800A99B4[D_8015045C[0]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, -1);
        } else {
            func_8013B0D8_ovl5(1, i, x, y, 8, 10, D_800A99B4[D_8015045C[i]].name, 5, 0, 0,
                               100, 12, 0x4A10, 0x4A0F, -1, 0);
        }
    }
    D_80150310 = 0;
    D_80150314 = i - 1;
    D_80150318 = i;
    if (arg0->unk18->unk0 >= i) {
        arg0->unk18->unk0 = i - 1;
    }
    func_801409D4_ovl5(1, 0, 0x10, 10, 0, 3);
    func_801409D4_ovl5(1, D_80150310, 0x17, 0, 0, 3);
    func_801409D4_ovl5(1, D_80150310 + arg0->unk18->unk0, 0x17, 1, 0, 0);
    a.n = 2;
    a.x = arg0->unk18->unk0 % 2 * 120 + 100;
    a.y = arg0->unk18->unk0 / 2 * 20 + 80;
    func_801390A8_ovl5(0, 10, a.x, a.y, 148, 32, 0x4A02, 0x4A01, -1, -1, 1);
    func_801409D4_ovl5(0, 10, 9, 0xFF00FF00, 0, 0);
    func_801409D4_ovl5(0, 10, 0x1A, 0, 0, 0);
    func_801409D4_ovl5(0, 10, 0, 5, 100, 0);
    arg0->unk4C4 = 0x80;
    *arg0->unk4C0 = -0x12;
    D_8016DA2C = 10;
}
