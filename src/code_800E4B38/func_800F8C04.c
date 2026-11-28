#include "common.h"

typedef struct {
    char pad0[0xC];
    s16 unkC;
    char padE[0x30];
    s16 unk3E;
    char pad40[0x28];
    f32 unk68;
    char pad6C[0x10];
    f32 unk7C;
    char pad80[4];
    u16 unk84;
} Pl;
typedef struct {
    char pad0[0x9E];
    s16 unk9E;
    char padA0[0x10];
    s16 unkB0;
    char padB2[0x3C];
    u8 unkEE;
    u8 unkEF;
} En;
typedef struct { char pad[0x2AC]; s16 unk2AC; char pad2AE[0x19A]; } E448;
extern E448 D_8008F99C[];
extern Pl *D_8015A6F0;
extern s16 D_8015A700[];
extern s32 D_8016B580[];
extern En *D_8016B8E8;
s32 func_800F6524();
s32 func_800F9288(void);
s32 func_800F9C6C(void);
s32 func_800F9C9C(void);
s32 func_800F9D70(s32);
void func_800FCEB4(s32);
void func_800FD0F0(s32, s32);

s32 func_800F8C04(void) {
    s32 a;
    s32 r;
    s32 *tbl;

    if (D_8016B8E8->unkEF & 1) {
        D_8015A6F0->unkC = 0x10;
    }
    if (D_8016B8E8->unkEE & 2) {
        a = 0x32;
        goto call;
    }
    if (!(D_8016B8E8->unkEE & 4) || D_8016B8E8->unkB0 < 0x96) {
        if (func_800F9288()) {
            return 1;
        }
    }
    if (D_8016B580[D_8016B8E8->unk9E] == 0) {
        return 0;
    }
    if (D_8015A6F0->unk84 != 0) {
        if (func_800F9C6C()) {
            return 1;
        }
    }
    switch (D_8016B580[D_8016B8E8->unk9E]) {
    case 0x105:
        r = func_800F6524();
        break;
    case 0x106:
        if (!(D_8016B8E8->unkEE & 4)) {
            return 0;
        }
        r = func_800F6524(D_8016B8E8);
        break;
    case 0x112:
        r = func_800F9D70(2);
        break;
    default:
        goto next;
    }
    if (!r) {
        goto zero;
    }
    return 1;
next:
    if (D_8015A6F0->unk68 > D_8015A6F0->unk7C) {
        a = 0x30;
        goto call;
    }
    tbl = D_8016B580;
    switch (D_8016B580[D_8016B8E8->unk9E]) {
    case 0xD1: a = 0x49; break;
    case 0xD2: a = 0x4A; break;
    case 0xD3: a = 0x4E; break;
    case 0xD4: a = 0x4F; break;
    case 0xD5: a = 0x4B; break;
    case 0xD6: a = 0x4C; break;
    case 0xD7: a = 0x50; break;
    case 0xD8: a = 0x51; break;
    default:
        goto other;
    }
call:
    func_800FCEB4(a);
    return 1;
other:
    if (func_800F9C9C()) {
        return 0;
    }
    switch (tbl[D_8016B8E8->unk9E]) {
    case 0xEC:
        if (D_8015A700[D_8008F99C[D_8016B8E8->unk9E].unk2AC] + 0x3322 == 0x3E3D && D_8015A6F0->unk3E < 0x46) {
            return 0;
        }
        func_800FD0F0(0x6E, 0x52);
        return 1;
    case 0xED:
        func_800FD0F0(0x6E, 0x53);
        return 1;
    case 0xEE:
        func_800FD0F0(0x6E, 0x54);
        return 1;
    case 0xEF:
        func_800FD0F0(0x6E, 0x55);
        return 1;
    case 0xF0:
        func_800FD0F0(0x6E, 0x60);
        return 1;
    case 0xF1:
        func_800FD0F0(0x6E, 0x61);
        return 1;
    case 0xF2:
        func_800FD0F0(0x6E, 0x62);
        return 1;
    case 0xFA:
        func_800FD0F0(0x6E, 0x63);
        return 1;
    }
zero:
    return 0;
}
