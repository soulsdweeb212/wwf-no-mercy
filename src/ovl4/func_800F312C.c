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
    s32 unk38;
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
    u8 unkED;
    u8 unkEE;
    u8 unkEF;
    char padF0[0xC];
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

extern s32 D_800A9950;
extern s32 D_80097EC0;
extern u8 D_80162A80;
extern s32 D_8016B594;
extern s8 D_8016B9CE;
extern s8 D_8016B9E0;
extern s16 D_8014541C[];
extern s16 D_80145428[];
extern s16 D_80145434[];
s32 func_800F4B30(void);
s32 func_800F64AC(void);
s32 func_800F6524(void);
s32 func_800F6798(void);
s32 func_800F7AAC(void);
s32 func_800FBEB4(void);
s8 func_800F0E0C(s32, s32);
s32 func_80138B14(s32);

void func_800F312C(void) {
    s32 chance;
    s32 weak;
    s32 chance2;
    s32 mask;

    if ((D_800A9950 & 0x400) && (D_8016B8E8->unkE9 & 0x10)) {
        func_800FCEB4(0x21);
        return;
    }
    if (func_800F4B30()) {
        return;
    }
    if ((D_8015A6F0->unk80 & 0x20) && !(D_80159618->unkE9 & 0x10) && func_80138B14(D_8016B8E8->unk9E)) {
        func_800FCEB4(0x23);
        return;
    }
    if (D_8015A6F0->unk48 == 0x26 && func_800F7AAC()) {
        return;
    }
    if ((D_8015A6F0->unk80 & 0x20) && func_800FBEB4()) {
        func_800FCEB4(0x3C);
        return;
    }
    if (!(D_80097EC0 & 0x4000) && (D_8016B8E8->unkE9 & 0x10) && (D_80162A80 & 1) && D_8016B594 < 5) {
        func_800FCEB4(0x21);
        return;
    }
    weak = func_800F64AC();
    if (D_800A9950 & 0x4000) {
        chance2 = D_80145428[D_8016B9E0] + 150;
    } else {
        chance2 = D_80145428[D_8016B9E0];
    }
    chance = D_8014541C[D_8016B9E0];
    if (func_8012E040(D_8015A6F0->unk20)) {
        if (D_8015A6F0->unk42 != D_8015A6F0->unk54) {
            if (func_8012E040(chance2) && !func_800F0E0C(0x21, 10) && !func_800F0E0C(0x22, 10)) {
                func_800FCEB4(0x23);
                return;
            }
            if ((D_8016B8E8->unkE9 & 0x10)
                || ((D_8015A6F0->unk80 & 0x20) && func_80138B14(D_8016B8E8->unk9E))) {
                func_800FCEB4(0x21);
                return;
            }
        } else {
            mask = 0x80;
            switch (D_8015A6F0->unk48) {
            case 0xF:
                if (weak) {
                    chance += 200;
                }
                mask = 0x100;
                break;
            case 0x10:
            case 0x13:
                if (D_8015A6F0->unk48 == 0x13 && func_8012E040(D_80145434[D_8016B9CE]) && !(D_8016B8E8->unkEE & 4)) {
                    func_800FCEB4(0x31);
                    return;
                }
                if (weak) {
                    chance += 300;
                }
                break;
            case 0x11:
            case 0x12:
                if (weak) {
                    chance += 200;
                }
                chance /= 2;
                chance2 /= 2;
                break;
            default:
                if (weak) {
                    chance += 200;
                }
                chance /= 2;
                break;
            }
            if (func_8012E040(chance)) {
                if (func_8012E040(500)) {
                    if (func_800F6798()) {
                        return;
                    }
                } else if ((SLOT_PTR(Rec, D_8016B8E8->unk2E4)->unk38 & mask) && func_800F6524()) {
                    return;
                }
            }
            if (func_8012E040(chance2) && !func_800F0E0C(0x21, 10) && !func_800F0E0C(0x22, 10)) {
                func_800FCEB4(0x23);
                return;
            }
        }
    }
    if (!func_800F0E0C(0x23, 10) && !func_800F0E0C(0x24, 10)) {
        if (D_8016B8E8->unkE9 & 0x10) {
            func_800FCEB4(0x21);
        }
    } else {
        func_800FCEB4(0x68);
    }
}
