#include "common.h"

typedef struct Man { /* 0x358 bytes, D_80159990[] */
    u8 pad0[0x18];
    s32 unk18;
    u8 pad1C[0x2C];
    s32 unk48;
    u8 pad4C[0x34];
    u16 unk80;
    u16 unk82;
    u8 pad84[6];
    u16 unk8A;
    u16 unk8C;
    u16 unk8E;
    u8 pad90[0x22];
    s16 unkB2;
    u8 padB4[0x1C];
    s16 unkD0;
    u8 padD2[0x10];
    s8 unkE2;
    u8 padE3[0xC];
    u8 unkEF;
    u8 padF0[0x1FF];
    u8 unk2EF;
} Man;

typedef struct Task {
    u8 pad0[0x2C];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;

#ifdef TARGET_PC
/* PC: D_8014DA98 names an address before the object at D_8014DAC0, which the code reaches through it. On the PC the
 * two would be separate variables, so the PC counts from that object. */
extern u8 D_8014DAC0[];
#define D_8014DA98 ((s16 *)((uptr)D_8014DAC0 - 0x28))
#else
extern s16 D_8014DA98[];
#endif

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 */
void func_800EB6D4(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
void func_8013F8E4(Man *);

void func_800E7CA0(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 anim;

    if (man->unk82 & 8) {
        func_800EB6D4(man, (man->unk48 == 5) ? 0xB1 : 0xAE);
        return;
    }
    man->unk80 |= 1;
    switch (man->unk18) {
    case 0:
        man->unkE2 = man->unk2EF;
        switch (man->unkE2) {
        case 0:
        case 1:
        case 0xD:
        case 0x31:
            if (man->unkEF & 1) {
                anim = func_80130364(arg0, 1, 0);
            } else if (man->unk82 & 2) {
                func_8013F8E4(man);
                anim = 0x2DE1;
            } else if (man->unk82 & 0x400) {
                anim = 0x3204;
            } else {
                anim = (man->unkE2 == 1) ? 0x30E7 : 0x31C9;
            }
            break;
        case 2:
            anim = 0x2F8B;
            break;
        case 3:
            func_800EB6D4(man, 0x33);
            return;
        case 4:
            if (man->unk82 & 2) {
                func_8013F8E4(man);
                anim = 0x310E;
            } else {
                anim = (man->unkE2 == 1) ? 0x30E7 : 0x31C9;
            }
            break;
        case 9:
            anim = 0x2F3C;
            break;
        case 0xC:
            SLOT_PTR(Man, arg0->unk30)->unk8C |= 0x200;
            anim = func_80130364(arg0, 5, 0);
            break;
        default:
            if (man->unkE2 >= 0x14 && man->unkE2 < 0x30) {
                if (man->unkE2 & 1) {
                    man->unk8A |= 1;
                    anim = D_8014DA98[man->unkE2];
                } else {
                    man->unk8A &= ~1;
                    anim = D_8014DA98[man->unkE2];
                }
            } else {
                anim = 0x30E7;
            }
            break;
        }
        func_8012F848(man, anim, (man->unk82 & 2) ? 0 : (man->unk82 & 0x400) ? 9 : 1);
        man->unk18++;
        break;
    case 1:
        switch (man->unkE2) {
        case 0:
        case 1:
        case 0xD:
        case 0x31:
            if (man->unk8E & 0x40) {
                func_8012F848(SLOT_PTR(Man, arg0->unk2C), 0x3114, 3);
                func_800EB6D4(man, 0x50);
                man->unk18 = 5;
            } else {
                func_800EB6D4(man, 1);
            }
            break;
        case 2:
            if (man->unk8A & 0x10) {
                func_800EB6D4(man, 0x4F);
                man->unkB2 = 0x3C;
            } else {
                func_800EB6D4(man, 0x4E);
            }
            man->unk18 = 2;
            break;
        case 3:
            func_800EB6D4(man, 0x33);
            break;
        case 4:
            func_800EB6D4(man, 0x32);
            break;
        case 9:
            func_800EB6D4(man, 0xA);
            man->unk18 = 3;
            man->unkB2 = 0;
            man->unkD0 = 0;
            break;
        case 0xC:
            func_800EB6D4(man, 0xA5);
            break;
        default:
            if (man->unkE2 >= 0x14 && man->unkE2 < 0x30) {
                if (man->unk8A & 0x10) {
                    func_800EB6D4(man, 0x4F);
                } else {
                    func_800EB6D4(man, 0x4E);
                }
            } else {
                func_800EB6D4(man, 1);
            }
            break;
        }
        man->unk8A &= ~0x10;
        break;
    }
}
