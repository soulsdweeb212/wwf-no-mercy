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
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800FD5FC */
f32 func_800FD5FC(s32, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
s32 func_8012DFF4(void);

void func_8010B1C4(void) {
    s32 n;
    s32 r;
    f32 speed;
    f32 t;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (D_8015A6F0->unk82 & 1) {
            switch (D_8015A6F0->unk24) {
            case 0xD:
                D_8015A6F0->unkC = D_8015A6F0->unkE = D_8015A6F0->unk10;
                break;
            case 0x1C:
                D_8015A6F0->unk4++;
                break;
            default:
                func_800FCEB4(0);
                break;
            }
        } else {
            func_800FCEB4(0);
        }
        break;
    case 1:
        switch (D_8015A6F0->unk48) {
        case 0x1D:
        case 0x1F:
            break;
        case 0x14:
        case 0x17:
            D_8015A6F0->unk9C = D_8015A6F0->unk52;
            n = D_8015A6F0->unk6C[D_8015A6F0->unk9C] * 0.29454545454545455;
            speed = func_80131C40(D_8016B8E8, 8);
            t = func_800FD5FC(D_8015A6F0->unk9C, &D_80159674) * 2 / speed;
            D_8015A6F0->unk18 = n - (s32) (t + 18.0f);
            D_8015A6F0->unk4++;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 2:
        if (--D_8015A6F0->unk18 <= 0) {
            D_8015A6F0->unkC = D_8014D218[D_8015A6F0->unk9C] | 4;
            D_8015A6F0->unk4++;
        }
        break;
    case 3:
        switch (D_8015A6F0->unk24) {
        case 2:
            break;
        case 4:
            D_8015A6F0->unk4++;
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 4:
        switch (D_8015A6F0->unk24) {
        case 2:
            D_8015A6F0->unk4++;
            break;
        case 4:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    case 5:
        switch (D_8015A6F0->unk24) {
        case 2:
            if (D_8016B8E8->unk18 == 2) {
                if (D_8015A6F0->unk60 < 185.0 && func_8012E040(D_8015A6F0->unk20)) {
                    switch (D_8015A6F0->unk48) {
                    case 8:
                    case 0xB:
                        D_8015A6F0->unkC = 0x20;
                        return;
                    }
                }
                if (D_80159618->unk80 & 3) {
                    if (func_8012E040(D_8015A6F0->unk20)) {
                        r = func_8012DFF4();
                        if (r < 200) {
                            D_8015A6F0->unkC = 0x10;
                        } else if (r < 600) {
                            D_8015A6F0->unkC = 0x20;
                        } else {
                            func_800FCEB4(0x77);
                        }
                    } else {
                        func_800FCEB4(0x77);
                    }
                } else {
                    D_8015A6F0->unkC = 0x8000;
                }
            }
            break;
        case 4:
            func_800FCEB4(0x77);
            break;
        case 5:
        case 0xB:
            break;
        default:
            func_800FCEB4(0);
            break;
        }
        break;
    }
}
