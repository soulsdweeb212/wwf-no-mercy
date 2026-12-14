#include "common.h"

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;
typedef struct Item {
    char pad0[0x44];
    Vec3 unk44;
    char pad50[0x64];
} Item;                                 /* 0xB4 */
typedef struct Man {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x10];
    s32 unk2C;
    s32 unk30;
    char pad34[0x1C];
    s32 unk50;                          /* the one hit: man, or 100 + item */
    char pad54[0x2C];
    u16 unk80;
    u16 unk82;
    char pad84[0x4];
    u16 unk88;
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    char padA4[0xE];
    s16 unkB2;
    char padB4[0x36];
    u8 unkEA;
    char padEB[0x11];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x10];
    Vec3 unk120;
    char pad12C[0x1E4];
    SLOT_OF(Move) unk310;
    char pad314[0x12];
    s8 unk326;
    char pad327[0x31];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    s32 unk4;
    char pad8[0x24];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s32 D_8014DB60[];
extern Man D_80159990[];
extern s32 D_80162A7C;
#ifdef TARGET_PC
/* PC: D_801667C0 names a place 100 rows before the records at D_8016AE10, whose numbers start at 100. On the PC the
 * two would be separate variables, so the PC counts from the records. */
extern u8 D_8016AE10[];
#define D_801667C0 ((Item *)((uptr)D_8016AE10 - 0x4650))
#else
extern Item D_801667C0[];               /* entry 100 is the first of the items D_8016AE10 */
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EBA84 */
void func_800EB6D4(Man *, s32);
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
void func_800ED6E8(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 and func_80112074 */
void func_800EE1E4(Man *);
void func_80112074(Man *, Man *);
#endif
s32 func_8012069C(Man *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C928 */
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E0DC(s32);
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EA9C and func_8012EAC4 */
s32 func_8012EA9C(Vec3 *, Vec3 *);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);
void func_80138F54(Man *, Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801399B0 */
void func_801399B0(Man *, Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80139E74 */
void func_80139E74(Man *);
#endif
s32 func_8013A1A4(Man *, Man *);
void func_8013A2F0(Man *, Man *);
void func_8013A63C(Man *, s32);
void func_80141D70(s32, s32, Vec3 *);

/* states 79 to 7D */
void func_8013C164(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *opp = SLOT_PTR(Man, arg0->unk30);
    Man *other;
    Vec3 dir;
    s32 angle;

    man->unk80 |= 4;
    switch (man->unk18) {
    case 0:
        man->unkEA = 0;
        if (man->unk82 & 8) {
            func_8012F848(man, func_80130878(man, 0), 0);
            func_80138F54(man, opp);
            func_8012F848(man, 0x2F3B, 9);
            man->unk18++;
        } else {
            func_8012F848(man, func_80130878(man, 0), 1);
            func_80138F54(man, opp);
            func_8012F848(man, 0x2F3B, 1);
            man->unk18++;
        }
        break;
    case 1:
        if (func_800EBA84(man, man->unk2C, 0x88, 0)) {
            func_8012F848(man, func_80130878(man, 0), 1);
            man->unk18++;
        }
        break;
    case 2:
        if (man->unkEA & 2) {
            if (opp->unk80 & 0xC0) {
                opp->unk80 |= 8;
                D_80159990[opp->unk8].unk80 |= 8;
                man->unk50 = func_8012069C(man, 0, 0xE);
                opp->unk80 &= ~8;
                D_80159990[opp->unk8].unk80 &= ~8;
            } else {
                man->unk50 = func_8012069C(man, 0, 0xE);
            }
            if (man->unk50 != -1) {
                if (man->unk50 < 100) {
                    other = &D_80159990[man->unk50];
                    man->unkEA |= 8;
                    if ((other->unk80 & 8) || (other->unk80 & 0xC0)) {
                        switch (other->unk14) {
                        case 0x44:
                        case 0x48:
                        case 0x4A:
                            other->unk9C |= 0x10;
                            man->unkEA |= 0x20;
                            break;
                        case 0x45:
                        case 0x49:
                        case 0x4B:
                            D_80159990[other->unk8].unk9C |= 0x10;
                            man->unkEA |= 0x20;
                            break;
                        default:
                            other->unkB2 += 0x1E;
                            break;
                        }
                    } else {
                        man->unkEA |= 4;
                        func_8013A2F0(man, other);
                    }
                } else if (!(man->unkEA & 0x80)) {
                    func_8012EAC4(func_8012EA9C(&man->unk120, &D_801667C0[man->unk50].unk44), 1.0f, &dir);
                    func_80141D70(man->unk50 - 100, 3, &dir);
                }
                man->unk18++;
            }
        } else if (man->unk14 == 0x7C || man->unk14 == 0x7D) {
            man->unk50 = func_8012069C(man, 0, 0xF);
            if (man->unk50 != -1) {
                if (man->unk50 < 100) {
                    man->unkEA |= 8;
                    func_8013A2F0(man, &D_80159990[man->unk50]);
                } else if (!(man->unkEA & 0x80)) {
                    func_8012EAC4(func_8012EA9C(&man->unk120, &D_801667C0[man->unk50].unk44), 1.0f, &dir);
                    func_80141D70(man->unk50 - 100, 3, &dir);
                }
                man->unk18++;
            }
        } else {
            man->unk50 = func_8012069C(man, 0, 0xD);
            if (man->unk50 != -1) {
                if (man->unk50 < 100) {
                    if (!func_8013A1A4(&D_80159990[man->unk50], man)) {
                        man->unkEA |= 8;
                        func_8013A2F0(man, &D_80159990[man->unk50]);
                    }
                } else if (!(man->unkEA & 0x80)) {
                    func_8012EAC4(func_8012EA9C(&man->unk120, &D_801667C0[man->unk50].unk44), 1.0f, &dir);
                    func_80141D70(man->unk50 - 100, 3, &dir);
                }
                man->unk18++;
            }
        }
    case 3:
        if (!(man->unkEA & 8)) {
            D_80162A7C &= ~D_8014DB60[arg0->unk0];
        }
        if (!(man->unkEA & 2)) {
            func_8013A63C(man, 0);
        }
        func_801399B0(man, opp, 0);
        if (man->unkA2 <= 0) {
            if (man->unk82 & 0x43) {
                man->unkFC.y = 90.0f;
            } else {
                man->unkFC.y = 0.0f;
            }
            if (man->unkEA & 2) {
                if (man->unkEA & 8) {
                    other = &D_80159990[man->unk50];
                    if (man->unkEA & 4) {
                        func_8012F848(man, func_80130878(man, 4), 1);
                        man->unk18 = 4;
                    } else if (man->unkEA & 0x10) {
                        func_800EB6D4(other, 0x31);
                        other->unk18 = 7;
                        other->unk8 = arg0->unk0;
                        if (!(other->unk8A & 1) && (SLOT_PTR(Move, man->unk310)->unk20 & 0x10)) {
                            func_8012F848(man, func_80130878(man, 2), 1);
                            man->unk18 = 6;
                        } else {
                            func_8012F848(man, func_80130878(man, 3), 1);
                            man->unk18 = 5;
                        }
                    } else if (SLOT_PTR(Move, man->unk310)->unk20 & 0x200) {
                        if (man->unkEA & 0x20) {
                            func_8012F848(man, func_80130878(man, 4), 1);
                            man->unk18 = 4;
                        } else {
                            if (arg0->unk0 != other->unkC) {
                                other->unk8 = arg0->unk0;
                            }
                            other->unk0 = arg0->unk0;
                            angle = func_8012E0DC(func_8012E294(man->unk2C, opp->unk10C));
                            if ((man->unkEA & 1) || man->unk50 != arg0->unk4 || (other->unk8A & 1) ||
                                angle < 0x2AB || angle >= 0x556) {
                                func_800EC8EC(man, other);
                                if (man->unkEA & 0x80) {
                                    other->unk326 *= 1.25;
                                }
                                func_800EB6D4(other, 0x63);
                                func_8012F848(man, func_80130878(man, 4), 1);
                                man->unk18 = 4;
                            } else {
                                func_8012F848(man, func_80130878(man, 1), 1);
                                man->unk80 |= 1;
                                man->unk88 |= 6;
                                opp->unk80 |= 1;
                                opp->unk88 |= 2;
                                man->unk30 = arg0->unk4;
                                func_800EC990(man, opp, 0);
                                func_800EB5E0(man, 0x44);
                                func_800EB5E0(opp, 0x45);
                                man->unk18 = 3;
                                opp->unk18 = 3;
                            }
                        }
                    } else {
                        func_8012F848(man, func_80130878(man, 1), 1);
                        if (!(man->unkEA & 0x20)) {
                            func_800EC8EC(man, other);
                            if (man->unkEA & 0x80) {
                                other->unk326 *= 1.25;
                            }
                            func_800EB6D4(other, 0x63);
                            if (arg0->unk0 != other->unkC) {
                                other->unk8 = arg0->unk0;
                            }
                            other->unk0 = arg0->unk0;
                        }
                        man->unk18 = 4;
                    }
                } else {
                    func_8012F848(man, func_80130878(man, 3), 1);
                    man->unk18 = 5;
                }
            } else {
                func_8012FFF0(man);
                if (man->unkEA & 8) {
                    func_800EC990(man, opp, 0);
                    func_800EB6D4(man, 0x30);
                } else {
                    func_80139E74(man);
                }
            }
        }
        break;
    case 4:
        func_8013A63C(man, 1);
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        func_800EE1E4(man);
        func_8012F660(arg0, 0x80);
        break;
    case 5:
        func_8013A63C(man, 1);
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        func_800EE1E4(man);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            func_80139E74(man);
        }
        break;
    case 6:
        func_8013A63C(man, 1);
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        func_800EE1E4(man);
        if (man->unkA2 <= 0) {
            func_800EC880(man, 0x1A);
            func_800EC8EC(man, man);
            if (man->unkEA & 0x80) {
                man->unk326 *= 1.25;
            }
            func_80112074(opp, man);
            func_8012FFF0(man);
            func_800ED6E8(man);
        }
        break;
    }
}
