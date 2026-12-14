#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Anim { char pad0[0x20]; s32 unk20; } Anim;
typedef struct Man {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[4];
    s32 unk14;
    s32 unk18;
    char pad1C[8];
    s32 unk24;
    char pad28[8];
    s32 unk30;
    s32 unk34;
    char pad38[0x28];
    s32 unk60;
    s32 unk64;
    char pad68[8];
    s32 unk70;
    s32 unk74;
    s32 unk78;
    char pad7C[4];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u16 unk86;
    u16 unk88;
    u16 unk8A;
    char pad8C[0x12];
    s16 unk9E;
    char padA0[2];
    s16 unkA2;
    s16 unkA4;
    char padA6[4];
    s16 unkAA;
    char padAC[0x20];
    s16 unkCC;
    char padCE[0x15];
    u8 unkE3;
    char padE4[8];
    u8 unkEC;
    char padED[0xA];
    u8 unkF7;
    char padF8[0x14];
    s32 unk10C;
    char pad110[0x1E1];
    u8 unk2F1;
    char pad2F2[0x1E];
    SLOT_OF(Anim) unk310;
    char pad314[0x44];
} Man;                          /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x28];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

s32 func_801250C4(Man *man, s32 anim) {
    if (man->unk74 & 0x2000000) {
        if (man->unk74 & 0x100000) {
            anim = 0x3116;
        }
        if (man->unk74 & 0x200000) {
            anim = 0x3118;
        }
        if (man->unk74 & 0x400000) {
            anim = 0x311A;
        }
        if (man->unk74 & 0x800000) {
            anim = 0x311C;
        }
        if (man->unk74 & 0x1000000) {
            anim = 0x311E;
        }
    } else {
        if (man->unk74 & 0x100000) {
            anim = 0x3115;
        }
        if (man->unk74 & 0x200000) {
            anim = 0x3117;
        }
        if (man->unk74 & 0x400000) {
            anim = 0x3119;
        }
        if (man->unk74 & 0x800000) {
            anim = 0x311B;
        }
        if (man->unk74 & 0x1000000) {
            anim = 0x311D;
        }
    }
    if (man->unkAA < 100) {
        anim += 0xE;
    }
    return anim;
}
