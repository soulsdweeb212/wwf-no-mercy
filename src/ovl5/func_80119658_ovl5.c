#include "common.h"

typedef struct List {
    s32 unk0;
    struct List *unk4;
} List;

typedef struct {
    char pad0[0xE];
    u16 unkE;
    char pad10[6];
    u16 unk16;
    List *unk18;
    List *unk1C;
    char pad20[0x3C];
    List unk5C;
    char pad64[0x45C];
    s32 *unk4C0;
    s32 unk4C4;
} Scene;

typedef struct { s32 n; f32 x; f32 y; f32 unkC; f32 unk10; } Arg;
typedef struct { s16 unk0; char name[0x36]; } Ent;

void func_80108548_ovl5(s32, s32);
s32 func_801409D4_ovl5();
void func_8011AF2C_ovl5(s32, s32, s32, s32);
void func_80113B2C_ovl5(char *, char *, s32, s32, s32);
void func_800E30B8_ovl1(void);
extern Ent D_800A99B4[];
extern s8 D_8015045C[12];
extern s32 D_80150310;
extern s32 D_80150318;
extern s32 D_8016D9E4;

void func_80119658_ovl5(Scene *arg0) {
    Arg a;
    s32 old;
    s32 dir;
    s32 n;
    List *p;

    old = arg0->unk18->unk0;
    dir = 0;
    if (arg0->unk16 & 0x400) {
        arg0->unk18->unk0 += 2;
        if (arg0->unk18->unk0 >= D_80150318) {
            arg0->unk18->unk0 &= 1;
        }
        dir = 2;
    }
    if (arg0->unk16 & 0x800) {
        arg0->unk18->unk0 -= 2;
        if (arg0->unk18->unk0 < 0) {
            if (D_80150318 & 1) {
                n = (arg0->unk18->unk0 & 1) + 1;
                arg0->unk18->unk0 = D_80150318 - n;
            } else {
                n = (arg0->unk18->unk0 & 1) - 2;
                arg0->unk18->unk0 = D_80150318 + n;
            }
        }
        dir = 0;
    }
    if (arg0->unk16 & 0x200) {
        arg0->unk18->unk0 -= 1;
        if ((arg0->unk18->unk0 + 2) % 2 == 1) {
            arg0->unk18->unk0 += 2;
        }
        if (arg0->unk18->unk0 >= D_80150318) {
            arg0->unk18->unk0 -= 1;
        }
        dir = 3;
    }
    if (arg0->unk16 & 0x100) {
        arg0->unk18->unk0 += 1;
        if ((arg0->unk18->unk0 + 2) % 2 == 0) {
            arg0->unk18->unk0 -= 2;
        }
        if (arg0->unk18->unk0 >= D_80150318) {
            arg0->unk18->unk0 -= 1;
        }
        dir = 1;
    }
    if (arg0->unk18->unk0 != old) {
        func_80108548_ovl5(0x401, 0x80);
        func_801409D4_ovl5(1, D_80150310 + old, 0x17, 0, 0, 0);
        func_801409D4_ovl5(1, D_80150310 + arg0->unk18->unk0, 0x17, 1, 0, 0);
        a.n = 2;
        a.x = arg0->unk18->unk0 % 2 * 120 + 100;
        a.y = arg0->unk18->unk0 / 2 * 20 + 80;
        func_801409D4_ovl5(0, 10, 0xB, &a, 0, 0);
        func_8011AF2C_ovl5(a.x, (s32)a.y - 8, 0, dir);
        func_8011AF2C_ovl5(a.x, (s32)a.y + 8, 0, dir);
        func_8011AF2C_ovl5((s32)a.x - 50, a.y, 1, dir);
        func_8011AF2C_ovl5((s32)a.x + 50, a.y, 1, dir);
    }
    if (arg0->unkE & 0x8000) {
        func_80108548_ovl5(0x402, 0x80);
        D_8016D9E4 = D_8015045C[arg0->unk18->unk0];
        func_80113B2C_ovl5("Stable Name", D_800A99B4[D_8016D9E4].name, 1, 14, 10);
        arg0->unk18 = p = &arg0->unk5C;
        if (p != NULL) {
            p->unk4 = arg0->unk1C;
        }
    } else if (arg0->unkE & 0x4000) {
        func_80108548_ovl5(0x403, 0x80);
        arg0->unk18 = arg0->unk18->unk4;
        func_800E30B8_ovl1();
    }
    arg0->unk4C4 = 0x80;
    *arg0->unk4C0 = -0x12;
}
