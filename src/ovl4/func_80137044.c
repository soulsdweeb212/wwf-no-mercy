#include "common.h"

typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                                  /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    char pad82[0x16];
    u16 unk98;
    char pad9A[0x2];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    s16 unkA4;
    s16 unkA6;
    char padA8[0x251];
    u8 unk2F9;
    char pad2FA[0xA];
    s8 unk304;
    char pad305[0x3];
    s16 unk308;
    char pad30A[0x6];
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
} Task;
extern u8 D_800A5720[][0x224];
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EC698 */
void func_800EC698(Man *, s32, s32);
#endif
void func_800ED6E8(Man *);
s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EE1E4 */
void func_800EE1E4(Man *);
#endif
s32 func_8011CD3C(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012CA7C */
u16 func_8012CA7C(Man *, Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);

/* state 48: the partner is in state 49 */
void func_80137044(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 n;

    switch (man->unk18) {
    case 0:
        man->unk80 |= 0x140;
        func_800EC698(man, man->unk304, D_800A5720[man->unk304][man->unk308] + 0x124);
        func_8012F848(man, func_80130878(man, 0), 1);
        if (SLOT_PTR(Move, man->unk310)->unk20 & 8) {
            man->unk80 |= 0x400;
        }
        man->unk18++;
        break;
    case 1:
        man->unk80 |= 0x140;
        if (SLOT_PTR(Move, man->unk310)->unk20 & 8) {
            man->unk80 |= 0x400;
        }
        if (arg0->unk14) {
            man->unk9C |= 0x100;
        } else {
            man->unk9C &= ~0x100;
        }
        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x400000)) {
            man->unk98 = func_8012CA7C(man, SLOT_PTR(void, arg0->unk30), 0, 0);
        }
        if (!(man->unk9C & 0x1F)) {
            if ((arg0->unk22 & 0x10) || func_800ED9C4()) {
                man->unk9C |= 1;
                SLOT_PTR(Man, arg0->unk30)->unk9C |= 1;
            }
        }
        if (man->unk9C & 8) {
            if (man->unk9C & 0x400) {
                man->unk9C = 0x408;
            } else {
                man->unk9C = 8;
            }
            SLOT_PTR(Man, arg0->unk30)->unk9C = man->unk9C;
        }
        if (man->unkA2 <= 0 || (man->unk9C & 0x10)) {
            if (man->unk9C & 0x1F) {
                man->unk9C |= 0x20;
                if (man->unk9C & 0x10) {
                    n = 6;
                } else if (man->unk9C & 8) {
                    n = 4;
                } else {
                    n = 2;
                }
                if (man->unk14 == 0x44) {
                    n += man->unkA6;
                } else {
                    n = func_80130878(man, n);
                }
                func_8012F848(man, n, 0);
                man->unk18++;
            }
        }
        break;
    case 2:
        if (!(SLOT_PTR(Move, man->unk310)->unk20 & 0x400000) || man->unkA4 > man->unk2F9) {
            func_8012CA7C(man, SLOT_PTR(void, arg0->unk30), 0, 0);
        }
        func_800EE1E4(man);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            func_800EB760(man);
            if (func_8011CD3C(man) < 0x31) {
                func_8011D05C(man, 3);
            }
            if ((SLOT_PTR(Move, man->unk310)->unk20 & 2) || (man->unk9C & 0x10)) {
                func_800ED6E8(man);
            } else {
                func_800EB6D4(man, 0x30);
            }
        }
        break;
    }
}
