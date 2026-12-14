#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                         /* 0x24 */
typedef struct Looks {
    char pad0[0x34];
    s32 unk34;
} Looks;
typedef struct Man {
    s32 unk0;
    s32 unk4;
    char pad8[0x4];
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    char pad18[0x8];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0x4];
    s32 unk34;
    char pad38[0x40];
    s32 unk78;
    char pad7C[0x6];
    u16 unk82;
    u16 unk84;
    char pad86[0x18];
    s16 unk9E;
    char padA0[0x49];
    u8 unkE9;
    char padEA[0x1FA];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x28];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0x18];
    u16 unk20;
    char pad22[0x4];
    u16 unk26;
    char pad28[0x4];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
} Task;
extern s32 D_80097EC0;
extern s16 D_801469D0[2][2][4];
extern s16 D_801469F0[2][2][2];
extern s16 D_80146A00[2][2][2];

void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
s32 func_800EDACC(Man *, s32, s32);
s32 func_8011C5AC(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80128F5C */
s32 func_80128F5C(Man *, Man *);
#endif

/* picks the move of the man who holds another by the buttons; 1 = a new state, 2 = none, 3 = blocked, 4 = turns round */
s32 func_8012888C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *opp = SLOT_PTR(Man, arg0->unk30);
    s32 move;
    s32 i;
    s32 j;
    s32 k;

    if ((man->unk78 & 0x240) == 0x240) {
        func_800EC698(man, arg0->unk0, 0x91);
        if (func_80128F5C(man, opp)) {
            return 3;
        }
        if (SLOT_PTR(Move, man->unk310)->unk20 & 0x1800) {
            if (man->unk82 & 2) {
                func_800EB77C(man, 0x59, opp, 0x5A);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    if ((man->unk78 & 0x140) == 0x140) {
        move = (man->unk78 & 0x80) ? 0x82 : 0x6C;
        func_800EC698(man, arg0->unk0, move);
        return func_80128F5C(man, opp) ? 3 : 0;
    }
    if (man->unk78 & 0x600) {
        if (man->unk78 & 0x400000) {
            move = (man->unk78 & 0x200) ? 0x93 : 0x97;
            if (func_800EDACC(man, 0, move)) {
                func_800EC698(man, arg0->unk0, move);
                return 0;
            }
        }
        if (arg0->unk26 & 0xC000) {
            if (man->unk78 & 0x200) {
                move = (man->unk78 & 4) ? 0x92 : 0x91;
            } else {
                move = (man->unk78 & 4) ? 0x96 : 0x95;
            }
            func_800EC698(man, arg0->unk0, move);
            if (func_80128F5C(man, opp)) {
                return 3;
            }
            if (SLOT_PTR(Move, man->unk310)->unk20 & 0x1800) {
                if (man->unk82 & 2) {
                    func_800EB77C(man, 0x59, opp, 0x5A);
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        if (arg0->unk26 & 4) {
            if (man->unk78 & 0x200) {
                func_800EB77C(man, 0x11, opp, 0x12);
                return 1;
            }
            func_800EB77C(man, 0x13, opp, 0x14);
            return 1;
        }
    }
    if (man->unk78 & 0x100) {
        if (man->unk78 & 0x400000) {
            if (man->unk78 & 4) {
                func_800EC698(man, arg0->unk0, (man->unk78 & 0x80) ? 0x8A : 0x80);
                return 0;
            }
        }
        if ((man->unk78 & 1) && (arg0->unk26 & 0xC030) == 0xC030 && (man->unk78 & 4) && (D_80097EC0 & 0x2000)) {
            if (man->unkC != man->unk9E) {
                func_800EC698(man, man->unkC, (man->unk78 & 0x80) ? 0x8A : 0x80);
                return 0;
            }
        }
        if (man->unk78 & 4) {
            if ((man->unk78 & 1) && (arg0->unk26 & 0xC000) == 0xC000 && !(opp->unkE9 & 1)) {
                func_800EC698(man, arg0->unk4, (man->unk78 & 0x80) ? 0x8A : 0x80);
                return 0;
            }
        }
        if ((arg0->unk26 & 0x20) && !(man->unk78 & 0x80)) {
            func_800EB77C(man, 0x3E, opp, 0x3F);
            return 1;
        }
        if (arg0->unk26 & 0xC000) {
            if (man->unk78 & 0x80) {
                i = 1;
            } else {
                i = 0;
            }
            if (man->unk78 & 4) {
                j = 1;
            } else {
                j = 0;
            }
            if (arg0->unk26 & 0x8000) {
                k = 0;
            } else {
                k = 1;
            }
            func_800EC698(man, arg0->unk0, D_80146A00[i][j][k]);
            return func_80128F5C(man, opp) ? 3 : 0;
        }
    }
    if ((arg0->unk26 & 4) && !(man->unk78 & 0x680)) {
        if (func_8011C5AC(arg0) == 2) {
            func_800EB77C(man, 0xD0, opp, 0xD1);
            return 1;
        }
        func_800EB77C(man, 0xB, opp, 0xC);
        return 1;
    }
    if (arg0->unk26 & 8) {
        if (!(man->unk78 & 0x700)) {
            if (!(man->unk78 & 0x80)) {
                if (func_8011C5AC(arg0) == 1) {
                    return 1;
                }
            }
        }
    }
    if ((arg0->unk26 & 1) && (D_80097EC0 & 0x10000) && !(man->unk78 & 0x180)) {
        man->unk78 |= 0x10000000;
        func_800EB77C(man, 0xB, opp, 0xC);
        return 1;
    }
    if (man->unk78 & 0x800) {
        if (man->unk78 & 0x400000) {
            if (man->unk78 & 4) {
                move = (man->unk78 & 0x80) ? 0x51 : 0x46;
                func_800EC698(man, arg0->unk0, move);
                return 0;
            }
        }
        if ((man->unk78 & 1) && (arg0->unk26 & 0xC030) == 0xC030 && (man->unk78 & 4) && (D_80097EC0 & 0x2000)) {
            if (man->unkC != man->unk9E) {
                move = (man->unk78 & 0x80) ? 0x51 : 0x46;
                func_800EC698(man, man->unkC, move);
                return 0;
            }
        }
        if ((man->unk78 & 1) && (arg0->unk26 & 0xC000) == 0xC000 && (man->unk78 & 4) && !(opp->unkE9 & 1)) {
            move = (man->unk78 & 0x80) ? 0x51 : 0x46;
            func_800EC698(man, arg0->unk4, move);
            return 0;
        }
        if (!(SLOT_PTR(Man, arg0->unk2C)->unk84 & 8) && (arg0->unk26 & 0x20)) {
            return 4;
        }
        if (arg0->unk26 & 0xC000) {
            if (man->unk78 & 0x80) {
                if (man->unk78 & 4) {
                    i = 1;
                } else {
                    i = 0;
                }
                if (arg0->unk26 & 0x8000) {
                    j = 0;
                } else {
                    j = 1;
                }
                if (arg0->unk20 & 0xF00) {
                    k = 1;
                } else {
                    k = 0;
                }
                move = D_801469F0[i][j][k];
            } else {
                if (man->unk78 & 4) {
                    i = 1;
                } else {
                    i = 0;
                }
                if (arg0->unk26 & 0x8000) {
                    j = 0;
                } else {
                    j = 1;
                }
                if (arg0->unk20 & 0x800) {
                    k = 2;
                } else if (arg0->unk20 & 0x400) {
                    k = 3;
                } else {
                    if (arg0->unk20 & 0x300) {
                        k = 1;
                    } else {
                        k = 0;
                    }
                }
                move = D_801469D0[i][j][k];
            }
            func_800EC698(man, arg0->unk0, move);
            if ((SLOT_PTR(Looks, opp->unk2E4)->unk34 & 0x1000) && !(SLOT_PTR(Move, man->unk310)->unk20 & 0x2000)) {
                move = (man->unk78 & 0x80) ? 0xA1 : 0x9F;
                func_800EC698(man, arg0->unk0, move);
            }
            return func_80128F5C(man, opp) ? 3 : 0;
        }
    }
    if (man->unk78 & 0x80) {
        if (arg0->unk26 & 8) {
            func_800EB77C(man, 0x81, opp, 0x82);
            return 1;
        }
        if (arg0->unk26 & 4) {
            func_800EB77C(man, 0x7F, opp, 0x80);
            return 1;
        }
    }
    return 2;
}
