#include "common.h"

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

typedef struct Pair8 {
    f32 a;
    f32 b;
} Pair8;

typedef struct E24 {
    char pad0[0x20];
    s32 unk20;
} E24;

/* state of one computer player, D_801596C0[man] */
typedef struct Brain {
    s32 unk0; /* handler number, index of D_80145A10[] */
    s32 unk4; /* step of the handler */
    s32 unk8;
    u16 unkC; /* buttons pressed */
    u16 unkE;
    u16 unk10;
    s8 unk12;
    s8 unk13;
    u8 unk14;
    char pad15[3];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24; /* own situation */
    f32 unk28[5];
    s16 unk3C;
    s16 unk3E;
    s16 unk40;
    s16 unk42;
    s16 unk44;
    char pad46[2];
    s32 unk48; /* opponent's situation */
    s16 unk4C;
    s16 unk4E;
    s16 unk50;
    s16 unk52;
    s16 unk54;
    s16 unk56;
    s32 unk58;
    s16 unk5C;
    s16 unk5E;
    f32 unk60; /* distance to the opponent */
    s32 unk64; /* angle to the opponent */
    f32 unk68;
    f32 unk6C[4]; /* distance to each corner */
    f32 unk7C;
    u8 unk80;
    char pad81;
    u16 unk82;
    u16 unk84;
    s16 unk86;
    SLOT_OF(E24) unk88;
    SLOT_OF(Pair8) unk8C;
    f32 unk90;
    char pad94[6];
    s16 unk9A;
    s32 unk9C;
    f32 unkA0;
    Vec3 unkA4;
} Brain;

typedef struct Rec {
    char pad0[6];
    s8 unk6;
    char pad7[0x2D];
    s32 unk34;
} Rec;

typedef struct Man {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x44];
    s32 unk60;
    char pad64[0x14];
    s32 unk78;
    char pad7C[4];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[8];
    u16 unk94;
    u16 unk96;
    u16 unk98;
    char pad9A[4];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    u8 unkEA;
    char padEB;
    u8 unkEC;
    char padED[0xF];
    Vec3 unkFC;
    char pad108[4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x1B8];
    SLOT_OF(Rec) unk2E4;
    char pad2E8[0x70];
} Man;

extern Brain *D_8015A6F0;
extern Man *D_8016B8E8;
extern Man *D_80159618;
extern Vec3 D_80159674;
extern Vec3 D_8016B9C0;

void func_800FCEB4(s32);
s32 func_8012E040(s32);

extern u16 D_8014D218[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC and func_8012E1E4 */
s32 func_8012E1E4(Vec3 *, Vec3 *);
f32 func_800FD5FC(s32, Vec3 *);
#endif
s32 func_8012E294(s32, s32);
s32 func_8012E0DC(s32);

void func_8010AC3C(void) {
    Brain *brain;
    s32 side;
    f32 dist;

    switch (D_8015A6F0->unk4) {
    case 0:
        side = (func_8012E1E4(&D_80159674, &D_8016B9C0) / 2) ^ 2;
        dist = func_800FD5FC(side, &D_80159674);
        D_8015A6F0->unk9C = D_8014D218[side];
        if ((D_8015A6F0->unk80 & 0x40) && dist < 200.0 && func_8012E040(700)) {
            D_8015A6F0->unk10 = D_8015A6F0->unk9C;
            D_8015A6F0->unk4++;
        } else {
            D_8015A6F0->unk10 = 0;
            D_8015A6F0->unk4++;
        }
        break;
    case 1:
        if (D_8015A6F0->unk24 == 1) {
            if (func_8012E0DC(func_8012E294(D_8016B8E8->unk10C, D_80159618->unk10C)) > 0x400) {
                if (D_8015A6F0->unk60 < 260.0) {
                    D_8015A6F0->unkC = 0x20;
                    if (SLOT_PTR(Rec, D_8016B8E8->unk2E4)->unk34 & 0x100000) {
                        D_8015A6F0->unkC = D_8015A6F0->unk9C | 0x20;
                    }
                    if ((SLOT_PTR(Rec, D_8016B8E8->unk2E4)->unk34 & 0x400000) && func_8012E040(500)) {
                        D_8015A6F0->unkC |= D_8015A6F0->unk9C;
                    }
                    D_8015A6F0->unk4++;
                    break;
                }
            }
            brain = D_8015A6F0;
            if (brain->unk48 != 2 && brain->unk48 != 3) {
                func_800FCEB4(0);
                break;
            }
            if (!(D_8016B8E8->unk98 & brain->unk10)) {
                brain->unkC = brain->unk10;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    case 2:
        if (D_8015A6F0->unk24 == 0x3A) {
            D_8015A6F0->unk4 = 3;
        } else {
            func_800FCEB4(0);
        }
        break;
    case 3:
        switch (D_8015A6F0->unk24) {
        case 0x2F:
        case 0x3A:
            break;
        default:
            func_800FCEB4(0xF);
            break;
        }
        break;
    }
}
