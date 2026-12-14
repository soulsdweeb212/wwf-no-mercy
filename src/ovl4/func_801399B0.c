#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct {
    Vec3 d;
    Vec3 len;
    Vec3 ang;
} Delta;
typedef struct Move {
    char pad0[0xD];
    s8 unkD;
} Move;
typedef struct Item {
    char pad0[0x14];
    s32 unk14[2];
    char pad1C[0x98];
} Item;                                  /* 0xB4 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    char pad30[0xC];
    s32 unk3C;
    s32 unk40;
    char pad44[0x3E];
    u16 unk82;
    char pad84[0x6];
    u16 unk8A;
    char pad8C[0x18];
    s16 unkA4;
    char padA6[0x2A];
    s16 unkD0;
    s16 unkD2;
    char padD4[0x16];
    u8 unkEA;
    char padEB[0x11];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x4];
    Vec3 unk114[20];
    char pad204[0x84];
    Vec3 unk288;
    char pad294[0xC];
    Vec3 unk2A0;
    char pad2AC[0x44];
    u8 unk2F0;
    u8 unk2F1;
    char pad2F2[0x8];
    u8 unk2FA;
    u8 unk2FB;
    char pad2FC[0x14];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
extern Item D_8016AE10[7];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 and func_8012E13C */
u16 func_8012C928(Man *, f32, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
void func_8012E374(Vec3 *, Vec3 *, s32, Vec3 *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
void func_8012EB34(Vec3 *, Vec3 *, Delta *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ECA0 and func_80131BD0 */
Vec3 *func_8012ECA0(Vec3 *, Vec3 *, Vec3 *);
void func_80131BD0(Man *, Vec3 *);
#endif
void func_80138F54(Man *, Man *);

/* the flight of a dive: turns and moves the man between two frames of the animation */
#ifdef TARGET_PC
void func_801399B0(void *arg0, void *arg1, s32 start) {
    /* PC: port_decls.h declares the records void *, because each caller has types of its own for them. */
    Man *man = arg0;
    Man *other = arg1;
#else
void func_801399B0(Man *man, Man *other, s32 start) {
#endif
    Delta delta;
    Vec3 pos;
    Vec3 rel;
    Vec3 pos2;
    Vec3 move;
    s32 a;
    s32 b;
    s32 limit;

    if (start && man->unkA4 == man->unk2FA) {
        func_80138F54(man, other);
    }
    man->unk8A |= 0x40;
    if (man->unkA4 >= man->unk2FA && man->unkA4 <= man->unk2FB) {
        man->unk82 &= ~0x18;
        D_8016AE10[man->unk3C].unk14[man->unk40] = -1;
        if (man->unkEA & 0x40) {
            if (man->unkD2 > 0) {
                func_8012ECA0(&man->unkFC, &man->unk114[1], &rel);
                func_8012E374(&man->unkFC, &rel, func_8012E294(0, man->unk10C), &pos);
                pos.y = man->unkFC.y;
                func_8012ECA0(&pos, &man->unkFC, &rel);
                man->unk10C = func_8012E13C(man->unk10C, func_8012E294(man->unk2C, man->unk10C) / man->unkD2);
                func_8012E374(&man->unk114[1], &rel, man->unk10C, &pos2);
                pos2.y = man->unkFC.y;
                func_8012ECA0(&man->unkFC, &pos2, &move);
                func_80131BD0(man, &move);
                man->unkD2--;
            }
            if (man->unkD0 > 0) {
                if (SLOT_PTR(Move, man->unk310)->unkD >= 0x14) {
                    if (SLOT_PTR(Move, man->unk310)->unkD == 0x14) {
                        a = 0x11;
                        b = 9;
                    } else {
                        a = 0xF;
                        b = 8;
                    }
                    pos.x = (man->unk114[a].x - man->unk114[b].x) * 0.5 + man->unk114[b].x;
                    pos.z = (man->unk114[a].z - man->unk114[b].z) * 0.5 + man->unk114[b].z;
                } else {
                    pos.x = man->unk114[SLOT_PTR(Move, man->unk310)->unkD].x;
                    pos.z = man->unk114[SLOT_PTR(Move, man->unk310)->unkD].z;
                }
                pos.y = 0;
                func_8012EB34(&pos, &man->unk2A0, &delta);
                func_8012EAC4((s32) delta.ang.y, delta.len.y / man->unkD0, &move);
                func_80131BD0(man, &move);
                switch (man->unk14) {
                case 0x79:
                case 0x7A:
                case 0x7B:
                case 0x7C:
                case 0x7D:
                    man->unkFC.y += man->unk288.y;
                    break;
                }
                man->unkD0--;
            }
        }
    }
    if ((man->unkEA & 2) && (other->unk14 != 0x31 || other->unk18 != 3)) {
        man->unkEA &= ~0x10;
    }
    if (man->unk14 == 0x7A) {
        limit = man->unk2F0;
    } else {
        limit = man->unk2F1;
    }
    if (man->unkA4 >= limit) {
        man->unk82 &= ~2;
        man->unk8A &= ~0x40;
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
    }
}
