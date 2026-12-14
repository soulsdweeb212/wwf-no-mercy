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

s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB704 */
void func_800EB704(Man *, s32);
#endif

void func_80127214(Man *a, Man *b, Man *c, s32 flags) {
    if (func_8012E294(a->unk10C, b->unk10C) < 0) {
        a->unk78 |= 0x8000;
        b->unk78 |= 0x10000;
    } else {
        a->unk78 |= 0x10000;
        b->unk78 |= 0x8000;
    }
    func_800EB704(a, 0x83);
    func_800EB704(b, 0x84);
    func_800EB704(c, 0x85);
    a->unk80 |= 1;
    a->unk88 |= 6;
    b->unk80 |= 1;
    b->unk88 |= 2;
    c->unk80 |= 1;
    c->unk88 |= 2;
    a->unk78 |= (b->unk78 & 4) | (flags & 0xFFFF);
    a->unk30 = b->unk9E;
    a->unk34 = c->unk9E;
    a->unk8 = c->unk9E;
    a->unk4 = b->unk9E;
    b->unk8 = c->unk9E;
    b->unk4 = a->unk9E;
    b->unk78 &= 0x18080;
    b->unk78 |= a->unk78 & 0x7000;
    c->unk8 = a->unk9E;
    c->unk0 = a->unk9E;
    c->unk4 = b->unk9E;
}
