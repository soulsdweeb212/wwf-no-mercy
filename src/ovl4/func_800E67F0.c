#include "common.h"

typedef struct Move { /* 0x24 bytes */
    u8 pad0[0x20];
    s32 unk20;
} Move;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    char pad0[0xC];
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    u16 unk8C;
    char pad8E[0x10];
    s16 unk9E;
    char padA0[0x2];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0xA];
    s16 unkB2;
    char padB4[0x1A];
    s16 unkCE;
    s16 unkD0;
    char padD2[0x17];
    u8 unkE9;
    char padEA[0x4];
    u8 unkEE;
    u8 unkEF;
    char padF0[0x5];
    u8 unkF5;
    char padF6[0x1F6];
    u8 unk2EC;
    char pad2ED[0x1B];
    s16 unk308;
    char pad30A[0x2];
    u16 unk30C;
    char pad30E[0x2];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;

typedef struct Task {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    u16 unk20;
    u16 unk22;
    char pad24[0x8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
} Task;

extern s32 D_801590C0[];
extern s32 D_80162A7C;
extern s32 D_80162A84;
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EC238(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
s32 func_800ED924(Man *);
void func_800EDA98(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Man *, Man *, Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100, func_8012C00C and func_8012C928 */
s32 func_8011D100(Man *, s32);
void func_8012C00C(Man *, f32);
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012DFF4(void);
s32 func_8012E0DC(s32);
s32 func_8012E1B4(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012ED34 */
s32 func_8012ED34(f32, f32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130364(Task *, s32, s32);
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80132FCC */
s32 func_80132FCC(u16);
#endif
void func_80137FD0(Man *);
s32 func_8013E108(Task *);
s32 func_8013E4C4(Task *);
s32 func_8013E798(Task *);
s32 func_8013E9C4(Task *);
s32 func_8013EB58(Task *);
s32 func_8013EE00(Task *);
s32 func_8013F538(Task *);
void func_80141880(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80142E24 */
s32 func_80142E24(Man *);
#endif

/* state 1B: the grapple attempt */
void func_800E67F0(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);
    s32 move;
    s32 anim;
    s32 wait;
    f32 speed;

    func_80137FD0(man);
    switch (man->unk18) {
    case 0:
        man->unk8C &= ~0x80;
        if (man->unkF5 & 1) {
            anim = func_80132FCC(arg0->unk20) + 0x329E;
        } else {
            D_801590C0[arg0->unk0] = func_8012ED34(arg0->unk18, arg0->unk1C);
            move = func_8012E1B4(D_801590C0[arg0->unk0]);
            if (D_8016B599 & 0x40) {
                func_80141880(man, 0);
                D_8016B599 |= 0x20;
                man->unk18 = 4;
                return;
            }
            if (man->unkEF & 1) {
                if (func_8011D100(man, 5)) {
                    man->unk84 |= 3;
                    func_800EDA98(arg0);
                }
                func_800EC880(man, 0x69);
                func_8012F848(man, func_80142E24(man) + 0x30DE, 3);
                man->unk30C = 0;
                man->unkD0 = 0;
                man->unk18 = 1;
                man->unk84 |= 0x24;
                return;
            }
            if (!(man->unk82 & 2)) {
                if (move == 2) {
                    man->unk18 = 7;
                    return;
                }
            }
            if (func_8011D100(man, 5)) {
                man->unk84 |= 3;
                if (man->unk82 & 2) {
                    func_800EC698(man, arg0->unk0, 0xEA);
                    anim = func_80130878(man, 0);
                } else {
                    func_800EC698(man, arg0->unk0, 0xE6);
                    anim = func_80130878(man, 0);
                    man->unk84 |= 0x10;
                }
                func_800EDA98(arg0);
                other->unkCE = 0;
            } else {
                if (man->unkEE & 4) {
                    if (man->unk82 & 2) {
                        move = 0xEA;
                    } else {
                        move = 0xE6;
                        man->unk84 |= 0x10;
                    }
                    func_800EC698(man, arg0->unk0, move);
                    anim = func_80130878(man, 0);
                } else {
                    if (man->unk82 & 2) {
                        move = 0xEA;
                    } else {
                        switch (move) {
                        case 1:
                            move = 0xE5;
                            break;
                        case 3:
                            move = 0xE4;
                            break;
                        default:
                            move = 0xE3;
                            break;
                        }
                    }
                    func_800EC698(man, arg0->unk0, move);
                    anim = func_80130878(man, 0);
                }
#ifdef TARGET_PC
                /* PC: the same text on more lines, because the macros of port.h make it long. */
                if (!(man->unk82 & 2) && man->unk9E != SLOT_PTR(Man, arg0->unk34)->unk9E &&
                    !(SLOT_PTR(Man, arg0->unk34)->unkE9 & 1) && SLOT_PTR(Man, arg0->unk34)->unk14 == 0x1B &&
                    SLOT_PTR(Man, arg0->unk34)->unkA4 < 10 && SLOT_PTR(Man, arg0->unk34)->unk308 == move) {
#else
                if (!(man->unk82 & 2) && man->unk9E != arg0->unk34->unk9E && !(arg0->unk34->unkE9 & 1) &&
                    arg0->unk34->unk14 == 0x1B && arg0->unk34->unkA4 < 10 && arg0->unk34->unk308 == move) {
#endif
                    func_800EC698(man, man->unkC, move);
                    anim = func_80130878(man, 0);
                }
            }
        }
        func_8012F848(man, anim, 3);
        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x1000000)) {
            man->unk84 |= 4;
        }
        man->unkD0 = man->unk30C;
        man->unk30C = 0;
        man->unk18++;
        break;
    case 1:
        if (man->unk82 & 2) {
            man->unk8A |= 0x800;
        } else if (!(other->unkE9 & 1) && !(man->unkF5 & 1) && !(man->unk84 & 0x29) && man->unkA4 < 7 &&
                   arg0->unk14 != 0) {
            if (func_8012E0DC(func_8012E294(D_801590C0[arg0->unk0], func_8012ED34(arg0->unk18, arg0->unk1C))) > 0x600) {
                if (other->unkEE & 4) {
                    move = 0xE6;
                } else {
                    move = func_8012DFF4() & 3;
                    if (move == 3) {
                        move = 4;
                    }
                    move += 0xE3;
                }
                func_800EC698(man, other->unk9E, move);
                func_8012F848(man, func_80130878(man, 0), 3);
                man->unk84 |= 1;
                man->unk84 &= ~4;
                if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x1000000)) {
                    man->unk84 |= 4;
                }
                man->unkD0 = man->unk30C;
                man->unk30C = 0;
            }
        }
        if (func_8013E108(arg0)) {
            func_800ED924(man);
            return;
        }
        if (func_8013E9C4(arg0)) {
            func_800ED924(man);
            return;
        }
        if (func_8013E798(arg0)) {
            return;
        }
        if (func_8013E4C4(arg0)) {
            func_800ED924(man);
            return;
        }
        if (func_8013EB58(arg0)) {
            func_800ED924(man);
            return;
        }
        if (func_8013EE00(arg0)) {
            func_800ED924(man);
            return;
        }
        if ((man->unkF5 & 1) && func_8013F538(arg0)) {
            return;
        }
        speed = 4.0f;
        func_8012C00C(man, speed);
        if (man->unk82 & 2) {
            speed = 1.0f;
        }
        func_8012C928(man, speed, 0, 0xFFFFE);
        if ((man->unk84 & 4) && man->unk2EC * 0.9 <= man->unkA4) {
            man->unk30C = man->unkD0;
        }
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unk84 & 4) {
                man->unk8C |= 0x80;
                if (!(man->unk82 & 0x3C4) || !(other->unk82 & 3)) {
                    if (!(man->unkF5 & 1)) {
                        func_800EC8EC(man, man);
                        func_8011CF9C(man, other, man);
                    }
                }
                if (!(man->unkF5 & 1) && !(man->unk84 & 0x10)) {
                    func_800EC238(man, other);
                }
                if (func_800ED924(man)) {
                    func_800EB5E0(man, 1);
                    func_8012F848(man, 0x2DE1, 2);
                } else {
                    func_800EB6D4(man, 1);
                }
            } else {
                func_8012F848(man, man->unkA6 + 1, 1);
                man->unk84 |= 0xC;
            }
        }
        break;
    case 2:
        func_800EC698(man, arg0->unk0, 0xE7);
        func_8012F848(man, func_80130878(man, 0), 1);
        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x1000000)) {
            man->unk84 |= 4;
        }
        if (func_8011D100(man, 5)) {
            man->unk84 |= 3;
            func_800EDA98(arg0);
        }
        man->unkD0 = man->unk30C;
        man->unk30C = 0;
        man->unk18++;
        break;
    case 3:
        if (func_8013E108(arg0)) {
            return;
        }
        if ((arg0->unk22 & 0x10) && func_8013E9C4(arg0)) {
            return;
        }
        if (func_8013E798(arg0)) {
            return;
        }
        if (func_8013E4C4(arg0)) {
            return;
        }
        if (func_8013EB58(arg0)) {
            return;
        }
        if (func_8013EE00(arg0)) {
            return;
        }
        speed = 4.0f;
        func_8012C00C(man, speed);
        func_8012C928(man, speed, 0, 0xFFFFE);
        if ((man->unk84 & 4) && man->unk2EC * 0.9 <= man->unkA4) {
            man->unk30C = man->unkD0;
        }
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unk84 & 4) {
                man->unk8C |= 0x80;
                if (!(man->unk82 & 0x3C4) || !(other->unk82 & 3)) {
                    func_800EC8EC(man, man);
                    func_8011CF9C(man, other, man);
                }
                func_800EC238(man, other);
                func_800EB6D4(man, 0x30);
            } else {
                func_8012F848(man, man->unkA6 + 1, 1);
                man->unk84 |= 4;
            }
        }
        break;
    case 4:
        func_800EC698(man, man->unk9E, 0xEB);
        func_8012F848(man, func_80130878(man, 0), 3);
        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x1000000)) {
            man->unk84 |= 4;
        }
        man->unkB2 = 0;
        man->unk18++;
        break;
    case 5:
        if (++man->unkB2 == 30 && man->unk9E == D_80162A84) {
            D_80162A7C |= 4;
        }
        speed = 4.0f;
        func_8012C00C(man, speed);
        func_8012C928(man, speed, 0, 0xFFFFE);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unk84 & 4) {
                wait = man->unk2EC;
                if (wait > 180) {
                    wait = 15;
                } else {
                    wait = 195 - wait;
                }
                man->unkB2 = wait;
                if (man->unk9E == D_80162A84) {
                    D_80162A7C |= 4;
                }
                func_8012F848(man, func_80130364(arg0, 7, 0), 3);
                man->unk18++;
            } else {
                func_8012F848(man, man->unkA6 + 1, 1);
                man->unk84 |= 4;
            }
        }
        break;
    case 6:
        if (--man->unkB2 == 0 && man->unk9E == D_80162A84 && (D_80162A7C & 0x100)) {
            D_80162A7C |= 1;
            D_8016B599 &= ~0x20;
        }
        if (man->unkB2 < -29) {
            man->unkB2 = -30;
        }
        break;
    case 7:
        man->unk80 |= 1;
        func_8012F848(man, 0x2F88, 3);
        man->unk18++;
        break;
    case 8:
        speed = 4.0f;
        man->unk80 |= 1;
        func_8012C00C(man, speed);
        func_8012C928(man, speed, 0, 0xFFFFE);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            man->unk18 = 2;
        }
        break;
    }
}
