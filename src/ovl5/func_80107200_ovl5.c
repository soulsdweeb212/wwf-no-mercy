#include "common.h"

typedef struct Scene Scene;

typedef struct {
    s32 unk0;
    s32 unk4;
    void (*unk8)(Scene *);
    void (*unkC)(Scene *);
    void (*unk10)(Scene *);
} Ent14;

typedef struct {
    char pad0[0x254];
    s32 unk254;
    s32 unk258;
    s32 unk25C;
    char pad260[8];
    s16 unk268;
    char pad26A[4];
    s16 unk26E;
    char pad270[0x3F];
    u8 unk2AF[0x69];
} Ent318;

struct Scene {
    s32 unk0;
    char unk4[0x14];
    Ent14 *unk18;
    Ent14 *unk1C;
    Ent14 unk20[0x1C];
    s16 unk250;
    char pad252[0x26A];
    Ent318 *unk4BC;
    s32 *unk4C0;
    s32 unk4C4[4];
    s32 unk4D4;
    u8 unk4D8;
    char pad4D9[0x7EF];
};


void func_8000B354(void);
void bzero(void *, s32);
void func_801388E0_ovl5(void);
void func_8010783C_ovl5(s32);
void func_80138FE8_ovl5(s32);
void func_801077D8_ovl5(Ent14 *);
void func_8001A4A4(s32, s32, u8 *, s32);
void func_80015378(s32);
void func_801469D0_ovl5(s32);
void func_800DA078_ovl1(void);
void func_800E451C_ovl1(void);
void func_80146EC0_ovl5(void *);
void func_800030F4(void);
void func_80017C64(s32, s32, s32);
void func_80140ED8_ovl5(void);
void func_80145880_ovl5(void);
s32 func_80108590_ovl5(void);
void func_801076A0_ovl5(Scene *);
void func_80146D54_ovl5(void);
void func_80130F08_ovl5(Scene *);
s32 func_801409D4_ovl5(s32, s32, s32, s32, s32, s32);
void func_80138CC0_ovl5(void);
void func_8000B468(void);
void func_8000093C(void *);
extern Scene D_8014E100;
extern s32 D_801056E0;
extern s32 D_801056DC;
extern Ent318 *D_80106128;
extern u8 D_80147100;
extern u8 D_80147101;
extern void *D_80147104;
extern s32 D_80090B94;
extern u8 D_800A9350;
extern s16 D_8009EDD4;

/* One frame of the scene: starts it, runs the current page, 1 when it has ended. */
s32 func_80107200_ovl5(void) {
    s32 i;

    if (D_80147100 == 0) {
        func_8000B354();
        bzero(&D_8014E100, 0xCC8);
        func_801388E0_ovl5();
        func_8010783C_ovl5(1);
        func_80138FE8_ovl5(1);
        func_801077D8_ovl5(D_8014E100.unk20);
        D_8014E100.unk0 = 0;
        D_8014E100.unk18 = D_8014E100.unk20;
        D_8014E100.unk1C = NULL;
        D_8014E100.unk4C0 = &D_801056E0;
        D_8014E100.unk4BC = D_80106128;
        for (i = 0; i < 4; i++) {
            D_8014E100.unk4BC[i].unk268 = i + 1;
            D_8014E100.unk4BC[i].unk26E = 0;
            D_8014E100.unk4BC[i].unk254 = 0;
            D_8014E100.unk4BC[i].unk258 = 0;
            D_8014E100.unk4BC[i].unk25C = 0;
            D_8014E100.unk4C4[i] = 0x80;
            func_8001A4A4(-1, 0, D_8014E100.unk4BC[i].unk2AF, 3);
            D_8014E100.unk4C0[i] = -0xF;
            func_80015378(i);
        }
        func_801469D0_ovl5(0);
        D_80147100 = 1;
        func_800DA078_ovl1();
        func_800E451C_ovl1();
        D_801056DC = 0;
        D_8014E100.unk4D4 = D_80090B94;
        D_8014E100.unk4D8 = D_800A9350;
    }
    func_80146EC0_ovl5(D_8014E100.unk4);
    if (D_8014E100.unk18 != D_8014E100.unk1C) {
        func_800030F4();
        if (D_8014E100.unk1C != NULL && D_8014E100.unk1C->unkC != NULL) {
            D_8014E100.unk1C->unkC(&D_8014E100);
        }
        if (D_8014E100.unk18 != NULL && D_8014E100.unk18->unk8 != NULL) {
            D_8014E100.unk18->unk8(&D_8014E100);
        }
        D_8014E100.unk1C = D_8014E100.unk18;
    }
    func_80017C64(D_8014E100.unk250, 2, -0x80);
    func_80140ED8_ovl5();
    func_80145880_ovl5();
    if (func_80108590_ovl5() != 0 && D_80147101 == 0 && D_8014E100.unk18 != NULL && D_8014E100.unk18->unk10 != NULL) {
        D_8014E100.unk18->unk10(&D_8014E100);
    }
    func_801076A0_ovl5(&D_8014E100);
    func_80146D54_ovl5();
    if (D_8014E100.unk0 == 6) {
        func_80130F08_ovl5(&D_8014E100);
    }
    if (D_8014E100.unk18 == NULL && D_80147101 == 0) {
        D_8014E100.unk250 = 0xE;
        func_801409D4_ovl5(0, 0, 0xF, 0xF, 0, 0);
        func_801409D4_ovl5(0, 4, 0xF, 0xF, -1, 0);
        func_801409D4_ovl5(0, 7, 0xF, 0xF, 0, 0);
        func_801409D4_ovl5(0, 6, 0xF, 0xF, 0, 0);
        func_801409D4_ovl5(0, 5, 0, 0x80, 0, 0);
        func_801409D4_ovl5(0, 8, 0xF, 0xF, -1, 0);
        func_801409D4_ovl5(0, 9, 0xF, 0xF, 0, 0);
        func_801409D4_ovl5(0, 0xA, 0xF, 0xF, 0, 0);
        func_801409D4_ovl5(0, 0x37, 0xF, 0xF, 0, 0);
        D_80147101 = 0x14;
    }
    if (D_80147101 != 0) {
        D_80147101--;
        if (D_80147101 == 0) {
            D_8009EDD4 = 0;
            func_80138CC0_ovl5();
            func_8000B468();
            if (D_80147104 != NULL) {
                func_8000093C(D_80147104);
                D_80147104 = NULL;
            }
            D_80147100 = 0;
            return 1;
        }
    }
    return 0;
}
