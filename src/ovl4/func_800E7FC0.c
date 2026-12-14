#include "common.h"

typedef struct Move { /* 0x24 bytes */
    u8 pad0[0x20];
    s32 unk20;
} Move;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x14];
    s32 unk14;
    s32 unk18;
    u8 pad1C[0x64];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u8 pad86[4];
    u16 unk8A;
    u16 unk8C;
    u8 pad8E[6];
    u16 unk94;
    u8 pad96[0x1E];
    s16 unkB4;
    s16 unkB6;
    s16 unkB8;
    s16 unkBA;
    s16 unkBC;
    u8 padBE[0x10];
    s16 unkCE;
    u8 padD0[0x12];
    s8 unkE2;
    u8 unkE3;
    u8 padE4[0xD];
    u8 unkF1;
    u8 padF2[0x21E];
    SLOT_OF(Move) unk310;
} Man;

typedef struct Task {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[8];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

extern s32 D_800A9950;
#ifdef TARGET_PC
/* PC: D_8014DA98 names an address before the object at D_8014DAC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014DAC0[];
#define D_8014DA98 ((s16 *)((uptr)D_8014DAC0 - 0x28))
#else
extern s16 D_8014DA98[];
#endif
extern u8 D_8016B599;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
s32 func_800ED954(Man *);
s32 func_800ED9C4(void);
s32 func_8011241C(Man *, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 and func_8012C928 */
s32 func_801128C8(Man *, s32, s32);
void func_8012C928(Man *, f32, s32, s32);
#endif
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
void func_8013026C(Man *);
void func_80132C30(Man *, s32, s32);
s32 func_80132E24(Man *, u16);
s32 func_80138E90(Man *);

void func_800E7FC0(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other;

    switch (man->unk18) {
    case 0:
        man->unkE3 = 0;
        man->unkB8 = 0;
        man->unkBC = -1;
        man->unkCE++;
        man->unkB4 = func_8011241C(man, SLOT_PTR(Man, arg0->unk30), 0);
        if ((man->unk94 & 0x79) && !(man->unk94 & 2)) {
            man->unkB4 = 15;
        }
        if (man->unk8C & 0x200) {
            man->unk8C = (man->unk8C & ~0x200) | 0x100;
            man->unk84 |= 2;
        }
        func_80132C30(man, 0, 0);
        if (!(man->unk84 & 2) && !func_800ED9C4() && !(man->unkF1 & 1) && !(man->unk80 & 0x10) && !(man->unk8C & 0x800) && func_800ED954(man) && func_801128C8(man, 0, 7)) {
            if (man->unk8C & 0x100) {
                man->unk8C &= ~0x100;
            } else {
                man->unk8C |= 0x100;
                man->unk84 |= 1;
            }
        }
        man->unk18++;
        /* fallthrough */
    case 1:
        man->unk80 |= 9;
        if (man->unkE2 < 0x14 || man->unkE2 >= 0x30) {
            if (man->unk8A & 1) {
                man->unkE2 = 0x2F;
            } else {
                man->unkE2 = 0x2E;
            }
        }
        func_8012F848(man, D_8014DA98[man->unkE2], 1);
        if (man->unk94 & 1) {
            man->unk94 |= 2;
        }
        man->unk18++;
        break;
    case 2:
        man->unk80 |= 8;
        if (man->unk84 & 1) {
            man->unk18 = 4;
            break;
        }
        if (man->unkE2 == 0x2E || man->unkE2 == 0x2F) {
            func_8012F848(man, (man->unkE2 == 0x2E) ? 0x324D : 0x324E, 6);
        }
        if ((D_800A9950 & 0x400) && (man->unk82 & 4) && !(man->unk94 & 1)) {
            man->unk80 |= 1;
            man->unk94 |= 0x10;
            break;
        }
        man->unk18++;
        break;
    case 3:
        man->unk80 |= 8;
        func_8012C928(man, 4.0f, 0, 0xFFFFE);
        if (D_8016B599 & 0x40) {
            if (man->unk94 & 4) {
                func_800EB6D4(man, 0x4F);
            }
            if (!(man->unk94 & 1) && func_80132E24(man, arg0->unk22)) {
                if (arg0->unk14 != 0 || func_80138E90(man)) {
                    man->unkB4 = 0;
                } else {
                    func_800EB6D4(man, 0x4F);
                }
            }
        } else {
            other = SLOT_PTR(Man, arg0->unk30);
            if (other->unk14 == 0x1B && (other->unk84 & 0x10)) {
                break;
            }
            if (man->unk84 & 2) {
                if (!(other->unk80 & 0x20)) {
                    man->unk84 &= ~2;
                }
                break;
            }
            if (func_80132E24(man, arg0->unk22)) {
                if (arg0->unk14 != 0 && !(man->unkF1 & 1)) {
                    man->unkB4 = 0;
                } else if (func_80138E90(man)) {
                    man->unkB4 = 0;
                } else if ((man->unk94 & 1) && (man->unk82 & 1)) {
                    func_800EB6D4(man, 0x99);
                } else {
                    func_800EB6D4(man, 0x4F);
                }
            }
        }
        break;
    case 4:
        func_8013026C(man);
        man->unk18++;
        break;
    case 5:
        func_8012F848(man, (man->unk8A & 1) ? 0x2F83 : 0x2F82, 6);
        man->unk18++;
        break;
    case 6:
        func_8012C928(man, 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x200);
        break;
    case 7:
#ifdef TARGET_PC
        /* PC: the same text on more lines, because the macros of port.h make it long. */
        func_8012F848(man, (man->unk8A & 1) ? 0x2F4C :
                      (SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk30)->unk310)->unk20 & 0x10) ? 0x2F4A : 0x2F4B, 6);
#else
        func_8012F848(man, (man->unk8A & 1) ? 0x2F4C : (arg0->unk30->unk310->unk20 & 0x10) ? 0x2F4A : 0x2F4B, 6);
#endif
        man->unk18++;
        /* fallthrough */
    case 8:
        func_8012C928(man, 2.0f, 0, 0xFFFFE);
        func_8012F660(arg0, 0x81);
        break;
    }
}
