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

void func_800EB77C(Man *, s32, Man *, s32);

void func_80126EEC(Man *a, Man *b) {
    if (b->unk82 & 8) {
        func_800EB77C(a, 0xB4, b, 0xB5);
        return;
    }
    if (a->unk82 & 2) {
        if ((b->unkEC & 6) ? !(b->unk8A & 1) : (a->unk78 & 0x80)) {
            func_800EB77C(a, 0x7F, b, 0x80);
            b->unk78 = a->unk78 & ~4;
            return;
        }
    }
    if (a->unk82 & 4) {
        if (b->unk82 & 2) {
            a->unk78 |= 0x20000;
            func_800EB77C(a, 0x9C, b, 0x9D);
            b->unk78 = a->unk78;
            return;
        }
        if (b->unk82 & 0x3C1) {
            a->unk78 |= 0x40000;
            func_800EB77C(a, 0x86, b, 0x87);
            b->unk78 = a->unk78;
            return;
        }
    }
    if ((a->unk82 & 1) && (b->unk82 & 0x400)) {
        func_800EB77C(a, 0xCD, b, 0xCE);
        return;
    }
    if (a->unk82 & 2) {
        a->unk78 |= 0x400;
    }
    if (b->unk82 & 2) {
        a->unk78 |= 0x200;
    }
    if (!(a->unk78 & 0x400) && (b->unkEC & 6)) {
        a->unk78 |= 0x100;
        a->unkCC = b->unkCC;
    }
    a->unk78 &= ~0x800;
    if (!(a->unk78 & 0x708)) {
        a->unk78 |= 0x800;
        if (!(a->unk78 & 0x708)) {
            if (a->unk78 & 0x40) {
                func_800EB77C(a, 0xA0, b, 0xA1);
                return;
            }
        }
    }
    func_800EB77C(a, 0x51, b, 0x52);
    b->unk78 = a->unk78 & ~4;
    b->unk80 &= ~0x20;
}
