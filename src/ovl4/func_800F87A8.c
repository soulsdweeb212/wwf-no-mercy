#include "common.h"

typedef struct { u8 pad[0x3C]; u16 unk3C; } Unk2E4;
typedef struct {
    u8 pad0[0x9E];
    s16 unk9E;
    u8 padA0[0xEE - 0xA0];
    u8 unkEE;
    u8 padEF[0x2E4 - 0xEF];
    SLOT_OF(Unk2E4) unk2E4;
} B;
typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x48 - 0x24];
    s32 unk48;
    s16 unk4C;
} D;

s32 func_800F6524(void);
s32 func_800F9A70(s32);
s32 func_800FA920(s32);
s32 func_8012E040(s32);
extern s8 D_80159510;
extern s8 D_80159624;
extern D *D_8015A6F0;
extern s8 D_8015A6F4;
extern s8 D_80162A78;
extern B *D_8016B8E8;

s32 func_800F87A8(void) {
    s32 chance;
    s32 v;

    if (!func_8012E040(D_8015A6F0->unk20)) {
        return 0;
    }
    if (D_8015A6F0->unk4C >= 100) {
        switch (D_8015A6F0->unk48) {
        case 0xF:
            v = D_80162A78;
            break;
        case 0x10:
        case 0x13:
            v = D_80159624;
            break;
        default:
            return 0;
        }
        chance = 0x32;
        if (v == 2) {
            chance = 0x1F4;
        }
    }
    if (D_8015A6F0->unk4C < 100) {
        switch (D_8015A6F0->unk48) {
        case 0xF:
            v = D_8015A6F4;
            break;
        case 0x10:
        case 0x13:
            v = D_80159510;
            break;
        default:
            return 0;
        }
        chance = 0x32;
        if (v == 2) {
            chance = 0x1F4;
        }
    }
    if (func_8012E040(chance)) {
        switch (D_8015A6F0->unk48) {
        case 0xF:
            if ((D_8016B8E8->unkEE & 4) && (SLOT_PTR(Unk2E4, D_8016B8E8->unk2E4)->unk3C & 0x400) && func_800F6524()) {
                return 1;
            }
            if (func_800F9A70(D_8016B8E8->unk9E)) {
                return 1;
            }
            break;
        case 0x10:
        case 0x13:
            if ((D_8016B8E8->unkEE & 4) && (SLOT_PTR(Unk2E4, D_8016B8E8->unk2E4)->unk3C & 0x200) && func_800F6524()) {
                return 1;
            }
            if (func_800FA920(D_8016B8E8->unk9E)) {
                return 1;
            }
            break;
        }
    }
    return 0;
}
