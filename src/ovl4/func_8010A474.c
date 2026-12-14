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

typedef struct E448 {
    char pad0[0x2AC];
    s16 unk2AC;
    char pad2AE[0x19A];
} E448;

typedef struct MoveHandler {
    s16 move; /* index of Brain.unk88 */
    s16 handler;
} MoveHandler;

#ifdef TARGET_PC
/* PC: D_8008F99C names an address before the object at D_8008FA70, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8008FA70[];
#define D_8008F99C ((E448 *)((uptr)D_8008FA70 - 0xD4))
#else
extern E448 D_8008F99C[];
#endif
extern s16 D_8015A700[];
extern MoveHandler D_80145F38[12];
extern s32 D_800A9950;
extern s8 D_8016B718[];
extern s32 D_8016B580[];
extern s8 D_80162A78;
extern s8 D_8015A6F4;
extern u16 D_8014D258[];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C, func_8012ED0C and func_8012ED34 */
f32 func_8012ED0C(f32, f32);
s32 func_8012ED34(f32, f32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E1CC(s32);
s32 func_8010A94C(void);

void func_8010A474(void) {
    f32 own;
    f32 his;
    MoveHandler *p;
    s32 i;
    s32 chance;

    switch (D_8015A6F0->unk4) {
    case 0:
        if (!(D_8015A6F0->unk82 & 1)) {
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        own = func_8012ED0C(D_80159674.x, D_80159674.z);
        his = func_8012ED0C(D_8016B9C0.x, D_8016B9C0.z);
        if (D_8015A6F0->unk86 == 8 && func_8010A94C()) {
            D_8015A6F0->unk4++;
            break;
        }
        for (p = D_80145F38, i = 0; i < 12; i++, p++) {
            if (D_8015A6F0->unk86 == p->handler) {
                if (SLOT_PTR(E24, D_8015A6F0->unk88)[p->move].unk20 & 0x200) {
                    if (func_8010A94C()) {
                        D_8015A6F0->unk4++;
                        return;
                    }
                    if (his > 60.0) {
                        D_8015A6F0->unk4++;
                        return;
                    }
                }
                break;
            }
        }
        if (his < 60.0) {
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        if (his < own) {
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        if (D_8015A6F0->unk86 == 0x52 && D_8015A700[D_8008F99C[D_8016B8E8->unk9E].unk2AC] + 0x3322 == 0x3E3D) {
            D_8015A6F0->unk4++;
            break;
        }
        if (!(D_8015A6F0->unk82 & 1) || !(D_800A9950 & 2) || D_8015A6F0->unk1C < 2) {
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        chance = 0;
        if (D_8015A6F0->unk50 > 30) {
            if (D_8015A6F0->unk86 == 8) {
                if (D_8016B718[D_8016B8E8->unk9E]) {
                    chance = 300;
                } else {
                    chance = 150;
                }
            } else {
                for (i = 0, p = D_80145F38; i < 12; i++, p++) {
                    if (D_8015A6F0->unk86 == p->handler) {
                        if (SLOT_PTR(E24, D_8015A6F0->unk88)[p->move].unk20 & 0x1E00) {
                            if (D_8016B718[D_8016B8E8->unk9E]) {
                                if (D_8016B580[D_8016B8E8->unk9E] == p->move) {
                                    chance = 1000;
                                } else {
                                    chance = 150;
                                }
                            } else if (D_80162A78 == 1 || D_8015A6F4 == 1) {
                                chance = 200;
                            } else {
                                chance = 50;
                            }
                        }
                        break;
                    }
                }
            }
        }
        if (!func_8012E040(chance)) {
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        D_8015A6F0->unk4++;
        break;
    case 1:
        if (D_8015A6F0->unk24 == 1) {
            D_8015A6F0->unkC = 2;
            D_8015A6F0->unkC |= D_8014D258[func_8012E1CC(func_8012E13C(func_8012ED34(D_8016B9C0.x, D_8016B9C0.z), 0x800))];
            D_8015A6F0->unk4++;
        } else {
            func_800FCEB4(D_8015A6F0->unk86);
        }
        break;
    case 2:
        if (D_8015A6F0->unk24 == 0x39) {
            if (func_8012ED0C(D_8016B9C0.x, D_8016B9C0.z) < 60.0) {
                D_8015A6F0->unk4++;
            } else {
                D_8015A6F0->unkC = 2;
                D_8015A6F0->unkC |= D_8014D258[func_8012E1CC(func_8012E13C(func_8012ED34(D_8016B9C0.x, D_8016B9C0.z), 0x800))];
            }
        } else {
            func_800FCEB4(D_8015A6F0->unk86);
        }
        break;
    case 3:
        switch (D_8015A6F0->unk24) {
        case 0x2F:
        case 0x39:
            break;
        default:
            func_800FCEB4(D_8015A6F0->unk86);
            break;
        }
        break;
    }
}
