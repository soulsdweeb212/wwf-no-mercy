#include "common.h"

typedef struct Move {
    u8 pad0[0x11];
    s8 unk11;
} Move;

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    s32 unk0;
    u8 pad4[0x14];
    s32 unk18;
    u8 pad1C[0x3C];
    s32 unk58;
    u8 pad5C[0x14];
    u32 unk70;
    u8 pad74[0xC];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    u8 pad86[4];
    u16 unk8A;
    u16 unk8C;
    u8 pad8E[4];
    u16 unk92;
    u16 unk94;
    u8 pad96[0xC];
    s16 unkA2;
    u8 padA4[0xE];
    s16 unkB2;
    u8 padB4[0x2E];
    s8 unkE2;
    u8 padE3[0x22D];
    SLOT_OF(Move) unk310;
} Man;

typedef struct Task {
    u8 pad0[0x20];
    u16 unk20;
    u16 unk22;
    u8 pad24[8];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
    SLOT_OF(Man) unk34;
    SLOT_OF(Man) unk38;
} Task;

extern s32 D_800A9950;
extern s8 D_8014503C[];
#ifdef TARGET_PC
/* PC: D_8014DA98 names an address before the object at D_8014DAC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014DAC0[];
#define D_8014DA98 ((s16 *)((uptr)D_8014DAC0 - 0x28))
#else
extern s16 D_8014DA98[];
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
void func_800EB948(Man *, s32);
s32 func_800ED9C4(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801128C8 */
s32 func_801128C8(Man *, s32, s32);
#endif
void func_80117EB0(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 and func_8012C928 */
void func_8011D100(Man *, s32);
void func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E040(s32);
void func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130180(Man *);

void func_800E7778(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 anim;

    func_8012C928(man, 2.0f, 0, 0xFFFFE);
    switch (man->unk18) {
    case 0:
        if (man->unk92 & 8) {
            func_800EB948(man, 2);
            break;
        }
        if (man->unk92 & 4) {
            anim = 0x313A;
        } else {
            anim = 0x313B;
            if (man->unk70 & 0xA) {
                anim = D_8014503C[SLOT_PTR(Move, SLOT_PTR(Man, arg0->unk38)->unk310)->unk11] * 2 + 0x313B;
            }
            if (man->unk8A & 2) {
                anim++;
            }
        }
        func_8012F848(man, anim, 3);
        man->unk18++;
        break;
    case 1:
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            func_80130180(man);
            func_800EB948(man, 2);
        }
        break;
    case 2:
        man->unk80 |= 1;
        func_8012F848(man, D_8014DA98[man->unkE2], 1);
        man->unk18++;
        break;
    case 3:
        func_8011D100(man, 4);
        func_8012F848(man, (man->unk8A & 1) ? 0x3144 : 0x3143, 6);
        man->unk18++;
        break;
    case 4:
        if (man->unkA2 <= 0) {
            func_8012F848(man, (man->unk8A & 1) ? 0x3146 : 0x3145, 6);
            man->unkB2 = 60;
            man->unk58++;
            if (!(man->unk92 & 0x20) || func_8012E040(500)) {
                man->unk84 |= 1;
            }
            man->unk18++;
        }
        break;
    case 5:
        if ((man->unk84 & 1) && (arg0->unk22 & 0xC030) && func_801128C8(man, 0, 6)) {
            man->unk92 |= 0x10;
        }
        if (--man->unkB2 < 0) {
            if (func_800ED9C4()) {
                man->unk92 |= 0x40;
            }
            if (man->unk92 & 0x10) {
                anim = (man->unk8A & 1) ? 0x314A : 0x3149;
                man->unk18 = 7;
            } else {
                anim = (man->unk8A & 1) ? 0x3148 : 0x3147;
                man->unk18++;
            }
            func_8012F848(man, anim, 6);
        }
        break;
    case 6:
        if (man->unk92 & 0x40) {
            man->unk8C |= 0x800;
        } else if (D_800A9950 & 0x80000) {
            if (man->unkA2 == 2) {
                func_800173C0(1);
                func_80117EB0(man, man->unk0);
            }
        } else {
            if (man->unkA2 == 2) {
                func_800173C0(1);
            }
            if (man->unkA2 == 1) {
                man->unk94 |= 0x40;
            }
        }
        /* fallthrough */
    case 7:
        func_8012F660(arg0, 0x200);
        break;
    }
}
