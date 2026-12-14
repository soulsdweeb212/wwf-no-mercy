#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Joint {
    char pad0[0x3C];
    Vec3 unk3C;
    char pad48[0x34];
} Joint;                                /* 0x7C */
typedef struct Move {
    char pad0[0xC];
    s8 unkC;
    char padD[0x13];
    s32 unk20;
} Move;
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0xC];
    s32 unk3C;
    char pad40[0x40];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    u16 unk8C;
    char pad8E[0x6];
    u16 unk94;
    char pad96[0x2];
    u16 unk98;
    char pad9A[0x2];
    u16 unk9C;
    s16 unk9E;
    char padA0[0x2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0x6];
    s16 unkAE;
    char padB0[0x4];
    s16 unkB4;
    char padB6[0x33];
    u8 unkE9;
    char padEA[0x2A];
    Vec3 unk114[20];
    char pad204[0xC0];
    f32 unk2C4[8];
    char pad2E4[0x15];
    u8 unk2F9;
    char pad2FA[0x16];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0x8];
    u16 unk20;
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    char pad34[0x8];
    SLOT_OF(Man) unk3C;
} Task;
extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_800A1160 is inside the object at D_800A1130. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_800A1130[];
#define D_800A1160 ((Joint (*)[23])(D_800A1130 + 0x30))
#else
extern Joint D_800A1160[][23];
#endif
extern s32 D_800A9950;
extern s32 D_801594C0[4];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800E1454(s16, s16);
void func_800E14A8(void);
void func_800E1510(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EC8EC(Man *, Man *);
void func_800ED6E8(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 and func_80112074 */
void func_800EE1E4(Man *);
void func_80112074(Man *, Man *);
#endif
s32 func_8011241C(Man *, Man *, s32);
void func_80117EB0(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801227A4 and func_8012CA7C */
void func_801227A4(Man *, Man *, Man *, s32);
u16 func_8012CA7C(Man *, Man *, s32, s32);
#endif
f32 func_8012E0F0(f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80130898 */
s32 func_80130898(s16, s32);
#endif
s32 func_80132C30(Man *, s32, s32);
s32 func_80132E24(Man *, u16);
void func_80137B6C(Man *, Man *, s32);

/* state 49: the partner of state 48 */
void func_80137364(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);
    s32 *count = &D_801594C0[man->unk9E];
    s32 i;
    s32 n;

    switch (man->unk18) {
    case 0:
        man->unk80 |= 0x180;
        if (SLOT_PTR(Move, other->unk310)->unk20 & 8) {
            man->unk80 |= 0x400;
        }
        func_8012F848(man, func_80130878(other, 1), 1);
        *count = 0;
        man->unkB4 = func_8011241C(man, other, 3);
        func_80132C30(man, 0, 0);
        if (!(D_80097EC0 & 0x80000) && (SLOT_PTR(Move, other->unk310)->unk20 & 0x80)
            && ((D_800A9950 & 0x4000) || (man->unk82 & 1)) && (man->unkE9 & other->unkE9 & 0x10)) {
            func_800E1454(4, 0);
        }
        man->unk18++;
        break;
    case 1:
        man->unk80 |= 0x180;
        if (SLOT_PTR(Move, other->unk310)->unk20 & 8) {
            man->unk80 |= 0x400;
        }
        func_80132E24(man, arg0->unk22);
        if (man->unkB4 < 0 && arg0->unk14) {
            man->unkB4 = 0;
        }
        if (man->unkB4 < 0 && !(other->unk9C & 0x1F)) {
            other->unk9C |= 2;
        }
        if (++*count >= 0x1F) {
            func_800EC8EC(other, man);
            func_80112074(other, man);
            *count = 0;
            if (!(other->unk9C & 0x100)) {
                if (!(other->unk9C & 0x1F) && (SLOT_PTR(Move, other->unk310)->unk20 & 0x80)
                    && man->unkAE < 0x5B && man->unk2C4[SLOT_PTR(Move, other->unk310)->unkC] <= 0.0) {
                    other->unk9C |= 8;
                    if ((D_800A9950 & 0x10) && !(D_80097EC0 & 0x80000)
                        && ((D_800A9950 & 0x4000) || (man->unk82 & 1)) && (man->unkE9 & other->unkE9 & 0x10)) {
                        other->unk9C |= 0x408;
                    }
                }
            }
        }
        if (!(SLOT_PTR(Move, other->unk310)->unk20 & 0x200000) && (D_800A9950 & 2) && (arg0->unk22 & 0xC03F)) {
            func_80137B6C(man, other, arg0->unk20);
        }
        if (!(SLOT_PTR(Move, other->unk310)->unk20 & 0x400000)) {
            man->unk98 = func_8012CA7C(man, other, 0, 0);
            if (!(other->unk9C & 0x1F) && (D_800A9950 & 2) && (man->unk82 & 1) && (SLOT_PTR(Move, other->unk310)->unk20 & 0x100)) {
                for (i = 1; i < 20; i++) {
                    if (func_8012E0F0(man->unk114[i].x) > 230.0 || func_8012E0F0(man->unk114[i].z) > 230.0
                        || func_8012E0F0(D_800A1160[man->unk9E][i].unk3C.x) > 230.0
                        || func_8012E0F0(D_800A1160[man->unk9E][i].unk3C.z) > 230.0) {
                        break;
                    }
                }
                if (i < 20) {
                    if (D_80097EC0 & 0x80000) {
                        other->unk9C |= 0x200;
                    } else {
                        other->unk9C |= 4;
                        if (man->unkE9 & other->unkE9 & 0x10) {
                            func_800E14A8();
                        }
                    }
                }
            }
        }
        if (other->unk9C & 0x20) {
            if (!(D_80097EC0 & 0x80000) && (SLOT_PTR(Move, other->unk310)->unk20 & 0x80) && !(other->unk9C & 0xC)
                && (man->unkE9 & other->unkE9 & 0x10)) {
                func_800E1510();
            }
            if (other->unk9C & 0x10) {
                n = 7;
            } else if (other->unk9C & 8) {
                n = 5;
            } else {
                n = 3;
            }
            func_8012F848(man, func_80130878(other, n), 0);
            man->unk18++;
        }
        break;
    case 2:
        if (!(SLOT_PTR(Move, other->unk310)->unk20 & 0x400000) || man->unkA4 > man->unk2F9) {
            func_8012CA7C(man, other, 0, 0);
        }
        if (man->unk9C & 8) {
            if (man->unk9C & 0x400) {
                if (man->unkA4 == func_80130898(other->unkA6, 2)) {
                    func_800173C0(1);
                    man->unk84 |= 1;
                    if (D_800A9950 & 0x80000) {
                        func_80117EB0(man, man->unk8);
                        man->unk2C4[SLOT_PTR(Move, other->unk310)->unkC] = 5.0f;
                    } else {
                        man->unk94 |= 0x20;
                    }
                }
                if (man->unkA2 <= 0 && !(man->unk94 & 0x21) && !(man->unk84 & 1)) {
                    func_800173C0(1);
                    if (D_800A9950 & 0x80000) {
                        func_80117EB0(man, man->unk8);
                        man->unk2C4[SLOT_PTR(Move, other->unk310)->unkC] = 5.0f;
                    } else {
                        man->unk94 |= 0x20;
                    }
                }
            }
        }
        func_800EE1E4(man);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if ((D_800A9950 & 0x80000) && (man->unk9C & 8) && (man->unk9C & 0x400)) {
                man->unk8A |= 0x10;
                func_800EB6D4(man, 0x30);
                break;
            }
            if ((man->unk82 & 0x3C4) || (SLOT_PTR(Move, other->unk310)->unk20 & 4) || (man->unk94 & 1) || (man->unk9C & 8)) {
                if ((man->unk9C & 8) && !(man->unk9C & 0x400)) {
                    man->unk8C |= 0x800;
                }
                func_800ED6E8(man);
            } else {
                man->unk8A |= 0x10;
                func_800EB6D4(man, 0x30);
            }
            if (!(man->unk94 & 1) || (man->unk94 & 2)) {
                func_801227A4(other, other, man, 2);
            }
        }
        break;
    }
}
