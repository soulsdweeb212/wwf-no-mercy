#include "common.h"

typedef struct Move { /* 0x24 bytes */
    u8 pad0[4];
    s16 unk4;
    u8 pad6[0x1A];
    s32 unk20;
} Move;

typedef struct Looks {
    u8 pad0[0x34];
    s32 unk34;
} Looks;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    char pad0[0x18];
    s32 unk18;
    char pad1C[0x14];
    s32 unk30;
    char pad34[0x44];
    s32 unk78;
    s32 unk7C;
    char pad80[0x8];
    u16 unk88;
    char pad8A[0x14];
    s16 unk9E;
    char padA0[0x12];
    s16 unkB2;
    char padB4[0x22];
    u16 unkD6;
    char padD8[0x18];
    u8 unkF0;
    char padF1[0x1F3];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x7];
    u8 unk2EF;
    char pad2F0[0x14];
    s8 unk304;
    char pad305[0x3];
    s16 unk308;
    char pad30A[0x6];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;

typedef struct Task {
    char pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern u16 D_8008FA70[][0x224];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
void func_80130038(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB77C(Man *, s32, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB7DC and func_800EC698 */
void func_800EB7DC(Man *, s32, Man *, s32);
void func_800EC698(Man *, s32, s32);
#endif
s32 func_800EC7D8(Man *, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC990 */
void func_800EC990(Man *, Man *, s32);
#endif
s32 func_800ED518(Man *, Man *);
s32 func_8012DFF4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);

s32 func_800ECEEC(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);
    s32 move;
    s32 flag;

    man->unkF0 &= 0xF8;
    other->unkF0 &= 0xF8;
    move = SLOT_PTR(Move, man->unk310)->unk4;
    if (man->unk2EF == 6 && move == 0) {
        func_8012FFF0(man);
        func_8012FFF0(other);
        func_800EB5E0(man, 0x51);
        man->unk18 = 2;
        man->unk78 = (other->unk78 & 4) | 0x880;
        if (man->unk78 & 4) {
            man->unkB2 = 0xD2;
        } else {
            man->unkB2 = 0x96;
        }
        func_8012F848(man, 0x2E85, 1);
        func_800EB5E0(other, 0x52);
        other->unk18 = 2;
        other->unkB2 = 0;
        other->unk78 = 0;
        func_8012F848(other, 0x2E86, 1);
        return 1;
    }
    if (SLOT_PTR(Move, man->unk310)->unk20 & 0x1E00) {
        func_80130038(man);
        func_80130038(other);
        other->unkD6 = D_8008FA70[man->unk304][man->unk308];
        if (SLOT_PTR(Move, man->unk310)->unk20 & 0x200) {
            func_800EB7DC(man, 0x4A, other, 0x4B);
        } else {
            func_800EB7DC(man, 0x48, other, 0x49);
        }
        func_800EC990(man, other, 0);
        return 1;
    }
    if (move != 0) {
        if (move == 0xBA || move == 0xBC || move == 0xBE) {
            man->unk30 = -1;
            man->unk88 &= ~4;
            func_8012FFF0(man);
            func_800EB6D4(man, 0x23);
            man->unk18 = 1;
        } else if (move == 0xC0 || move == 0xC2 || move == 0xC4 || move == 0xC6) {
            man->unk30 = -1;
            man->unk88 &= ~4;
            func_8012FFF0(man);
            func_800EB6D4(man, 7);
            man->unk18 = 1;
        } else {
            func_8012FFF0(man);
            func_8012FFF0(other);
            if (move >= 0xB4 && move < 0xCC) {
                flag = 0;
                switch (move) {
                case 0xB7:
                case 0xB8:
                    flag = 1;
                    break;
                case 0xBB:
                    flag = 2;
                    break;
                case 0xBD:
                    flag = 4;
                    break;
                case 0xBF:
                    flag = 8;
                    break;
                case 0xC1:
                    flag = 0x10;
                    break;
                case 0xC3:
                    flag = 0x20;
                    break;
                case 0xC5:
                    flag = 0x40;
                    break;
                case 0xC7:
                    flag = 0x80;
                    break;
                case 0xC9:
                    flag = 0x100;
                    break;
                case 0xCB:
                    flag = 0x200;
                    break;
                }
                man->unk7C = flag;
                func_800EB77C(man, 0x64, other, 0x65);
            } else if (move >= 0x6C && move < 0x7C) {
                func_800EC698(man, man->unk9E, move);
                func_8012F848(man, func_80130878(man, 0), 1);
                func_8012F848(other, func_80130878(man, 1), 1);
                man->unk78 |= 0x100;
                if (func_800ED518(other, man)) {
                    func_800EC698(other, man->unk9E, func_800EC7D8(man, other, 0));
                }
                func_800EB77C(man, 0x55, other, 0x56);
            } else {
                if (move >= 0x49 && move < 0x4D) {
                    move = func_8012DFF4() % 4 + 0x49;
                }
                if (move >= 0x4D && move < 0x51) {
                    move = func_8012DFF4() % 4 + 0x4D;
                }
                func_800EC698(man, man->unk9E, move);
                if (move >= 0x49 && move < 0x51) {
                    if (SLOT_PTR(Looks, other->unk2E4)->unk34 & 0x1000) {
                        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x2000)) {
                            func_800EC698(man, man->unk9E, 0xA1);
                        }
                        if (func_800ED518(other, man)) {
                            if (man->unk308 == 0xA1) {
                                func_800EC698(other, other->unk9E, 0xA2);
                            } else {
                                func_800EC698(other, other->unk9E, (man->unk308 >= 0x4D) ? 0x55 : 0x54);
                            }
                            func_8012F848(man, func_80130878(other, 1), 1);
                            func_8012F848(other, func_80130878(other, 0), 1);
                            func_800EB77C(other, 0x5F, man, 0x60);
                        } else {
                            func_8012F848(man, func_80130878(man, 0), 1);
                            func_8012F848(other, func_80130878(man, 1), 1);
                            func_800EB77C(man, 0x5F, other, 0x60);
                        }
                    } else {
                        func_8012F848(man, func_80130878(man, 0), 1);
                        func_8012F848(other, func_80130878(man, 1), 1);
                        func_800EB77C(man, 0x5F, other, 0x60);
                    }
                } else if (SLOT_PTR(Looks, other->unk2E4)->unk34 & 0x1000) {
                    if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x2000)) {
                        func_800EC698(man, man->unk9E, 0x9F);
                    }
                    if (func_800ED518(other, man)) {
                        if (man->unk308 == 0x9F) {
                            func_800EC698(other, other->unk9E, 0xA0);
                        } else {
                            func_800EC698(other, man->unk9E, func_800EC7D8(man, other, 0));
                        }
                    }
                    func_8012F848(man, func_80130878(man, 0), 1);
                    func_8012F848(other, func_80130878(man, 1), 1);
                    func_800EB77C(man, 0x5D, other, 0x5E);
                } else {
                    func_8012F848(man, func_80130878(man, 0), 1);
                    func_8012F848(other, func_80130878(man, 1), 1);
                    func_800EB77C(man, 0x5F, other, 0x60);
                }
            }
        }
        return 1;
    }
    return 0;
}
