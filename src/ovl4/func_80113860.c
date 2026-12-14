#include "common.h"

typedef struct {
    char pad0[0x20];
    s32 unk20;
} Move;
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x64];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[4];
    u16 unk8A;
    char pad8C[8];
    u16 unk94;
    char pad96[6];
    u16 unk9C;
    char pad9E[4];
    s16 unkA2;
    char padA4[2];
    s16 unkA6;
    char padA8[0xC];
    s16 unkB4;
    char padB6[4];
    s16 unkBA;
    char padBC[0x1A];
    s16 unkD6;
    char padD8[0x11];
    u8 unkE9;
    u8 unkEA;
    char padEB[0x21];
    s32 unk10C;
    char pad110[0x200];
    SLOT_OF(Move) unk310;
    char pad314[0x12];
    s8 unk326;
    char pad327[0x31];
} Man;                                  /* 0x358 */
typedef struct {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0xA];
    u16 unk22;
    char pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    char pad34[4];
    SLOT_OF(Man) unk38;
} Task;

extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_801591D0[];

void func_800E14A8(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 */
s32 func_800EBA84(Man *, s32, s32, s32);
#endif
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
s32 func_800ED6E8(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 and func_80112074 */
void func_800EE1E4(Man *);
void func_80112074(Man *, Man *);
#endif
s32 func_8011241C(Man *, Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Man *, Man *, Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C and func_8012E13C */
s32 func_8012CA7C(Man *, Man *, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);
s32 func_80132C30(Man *, s32, s32);

void func_80113860(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *other = SLOT_PTR(Man, arg0->unk30);
    u16 near = func_8012CA7C(man, other, 0, 0);
    s32 n;
    s32 r;
    s32 limit;

    switch (man->unk18) {
    case 0:
        man->unk80 |= 0x180;
        if (man->unk14 == 0x45) {
            n = other->unkA6 + 1;
            if (!(man->unk84 & 1)) {
                man->unkD6 = -1;
            }
        } else {
            n = func_80130878(other, 1);
        }
        func_8012F848(man, n, 1);
        D_801591D0[arg0->unk0] = 0;
        man->unkB4 = func_8011241C(man, other, 1);
        man->unkBA++;
        if ((D_800A9950 & 0x20) && ((D_800A9950 & 0x4000) || (man->unk82 & 1)) && (man->unkE9 & other->unkE9 & 0x10)) {
            man->unk8A |= 0x400;
        }
        if (man->unkB4 < 15) {
            man->unkB4 = 15;
        }
        func_80132C30(man, 0, 0);
        man->unk18++;
    case 1:
        man->unk80 |= 0x180;
        r = func_80132C30(man, arg0->unk22, 1);
        if (r != 0) {
            if (r == 1) {
                man->unkB4--;
            }
            if (r == 3) {
                man->unkB4 -= 2;
            }
            if (r == 4) {
                man->unkB4 -= 3;
            }
        }
        man->unkB4--;
        if (man->unkB4 < 0 && arg0->unk14 != 0) {
            man->unkB4 = 0;
        }
        if (man->unkB4 < 0 && !(other->unk9C & 0x1F)) {
            other->unk9C |= 2;
            func_800EC880(man, 0x13);
            func_800EC8EC(man, man);
            func_8011CF9C(other, man, man);
        }
        if (man->unk14 == 0x4B) {
            D_801591D0[arg0->unk0]++;
            limit = 30; /* a variable: the ROM compares with a register */
            if (D_801591D0[arg0->unk0] > limit) {
                func_800EC8EC(other, man);
                func_80112074(other, man);
                D_801591D0[arg0->unk0] = 0;
            }
        }
        if (near && !(other->unk9C & 0x1F) && (D_800A9950 & 2) && (man->unk82 & 1)) {
            if (D_80097EC0 & 0x80000) {
                other->unk9C |= 0x100;
            } else {
                other->unk9C |= 4;
                if (man->unkE9 & other->unkE9 & 0x10) {
                    func_800E14A8();
                }
            }
        }
        if (other->unk9C & 0x1F) {
            man->unk8A &= ~0x400;
        }
        if (other->unk9C & 0x20) {
            if (man->unk14 == 0x45) {
                n = other->unkA6 + 1;
            } else {
                if (other->unk9C & 0x10) {
                    n = 7;
                } else if (other->unk9C & 8) {
                    n = 5;
                } else {
                    n = 3;
                }
                n = func_80130878(other, n);
            }
            func_8012F848(man, n, 6);
            man->unk18++;
        }
        break;
    case 2:
        func_800EE1E4(man);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (D_800A9950 & 0x80000) {
                man->unk8A |= 0x10;
                func_800EB6D4(man, 0x30);
                man->unk94 &= ~3;
            } else if (man->unk14 == 0x45) {
                if (man->unk94 & 1) {
                    func_800ED6E8(man);
                } else {
                    man->unk8A |= 0x10;
                    func_800EB6D4(man, 0x30);
                }
            } else {
                if ((man->unk82 & 0x3C4) || (SLOT_PTR(Move, other->unk310)->unk20 & 4) || (man->unk9C & 0x40) || (man->unk94 & 1)) {
                    func_800ED6E8(man);
                } else {
                    man->unk8A |= 0x10;
                    func_800EB6D4(man, 0x30);
                }
            }
        }
        break;
    case 3:
        man->unk80 |= 9;
        func_8012F848(man, 0x3265, 1);
        func_800EC8EC(SLOT_PTR(Man, arg0->unk38), man);
        if (SLOT_PTR(Man, arg0->unk38)->unkEA & 0x80) {
            man->unk326 = man->unk326 * 1.25;
        }
        func_80112074(SLOT_PTR(Man, arg0->unk38), man);
        man->unk18++;
        break;
    case 4:
        man->unk80 |= 9;
        if (func_8012E294(man->unk10C, other->unk10C) < 0) {
            func_800EBA84(man, func_8012E13C(other->unk10C, -0x400), 0x16, 0);
        } else {
            func_800EBA84(man, func_8012E13C(other->unk10C, 0x400), 0x16, 0);
        }
        if (man->unkA2 <= 0 && other->unk18 != 3) {
            func_800EB948(man, 0);
            man->unk84 |= 1;
        }
        break;
    }
}
