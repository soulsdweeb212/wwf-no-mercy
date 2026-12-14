#include "common.h"

typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    s32 unk18;
    char pad1C[0x8];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x54];
    u16 unk84;
    char pad86[0xE];
    u16 unk94;
    char pad96[0x6];
    u16 unk9C;
    s16 unk9E;
    char padA0[0x2];
    s16 unkA2;
    s16 unkA4;
    char padA6[0x4];
    s16 unkAA;
    char padAC[0x24];
    s16 unkD0;
    char padD2[0x10];
    s8 unkE2;
    char padE3[0x6];
    u8 unkE9;
    char padEA[0xC];
    u8 unkF6;
    char padF7[0x261];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    char pad18[0xA];
    u16 unk22;
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern s32 D_80146360[];
extern Man D_80159990[4];
void func_80017780(s16, s16);
void func_800E01A4(s16);
void func_800E14A8(void);
void func_800E14C8(void);
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84 and func_8012C928 */
void func_800EBA84(Man *, s32, s32, s32);
u16 func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif

/* state A6: counts to three while unk30 is in state 44 / 4A or is held by such a man */
void func_80135720(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *own;
    Man *opp;
    s32 step;
    s32 anim;

    switch (SLOT_PTR(Man, arg0->unk30)->unk14) {
    case 0x44:
    case 0x4A:
        own = SLOT_PTR(Man, arg0->unk30);
        opp = &D_80159990[own->unk8];
        break;
    default:
        opp = SLOT_PTR(Man, arg0->unk30);
        own = &D_80159990[opp->unk8];
        break;
    }
    func_8012C928(man, 4.0f, 0, 0xFFFFE);
    if (man->unk84 & 4) {
        man->unk18 = 9;
    }
    switch (man->unk18) {
    case 0:
        man->unkD0 = 0;
        man->unkF6 |= 1;
        if (own->unk9C & 0x100) {
            func_800EB948(man, 7);
            break;
        }
        if (man->unkE2 != 2) {
            func_8012F848(man, 0x2F88, 3);
            func_800EBA84(man, man->unk24, 0xE3, 0);
            if (man->unkA2 > 0) {
                break;
            }
        }
        func_800EB948(man, 1);
        break;
    case 1:
        func_800EBA84(man, man->unk24, 0xE3, 0);
        if (own->unk9C & 0x100) {
            func_800EB948(man, 7);
            break;
        }
        func_8012F848(man, 0x3285, 3);
        if (man->unkA2 <= 0) {
            func_800EB948(man, 2);
        }
        break;
    case 2:
        func_8012F848(man, 0x3286, 3);
        func_800EBA84(man, man->unk24, 0xE3, 0);
        if ((arg0->unk22 & 2) || (man->unk84 & 2)) {
            man->unk84 &= ~2;
            if (man->unkD0 >= 2) {
                step = 4;
            } else {
                step = 3;
            }
            func_800EB948(man, step);
        } else if ((arg0->unk22 & 0xEF3F) || arg0->unk14 || (own->unk9C & 0x1F)) {
            func_800EB948(man, 6);
        }
        break;
    case 3:
        func_8012F848(man, 0x3289, 3);
        if (own->unk9C & 0x1F) {
            func_800EB948(man, 6);
            break;
        }
        if (man->unkA4 == 5) {
            man->unkD0++;
            func_800E01A4(man->unkD0);
            if (opp->unkAA < 0x32) {
                func_80017780(opp->unk9E, D_80146360[man->unkD0 - 1]);
            }
        }
        if (man->unkA4 >= 5 && (arg0->unk22 & 2)) {
            man->unk84 |= 2;
        }
        if (man->unkA2 <= 0) {
            func_800EB948(man, 2);
        }
        break;
    case 4:
        func_8012F848(man, 0x328A, 3);
        if (own->unk9C & 0x1F) {
            man->unk84 |= 1;
            func_800EB948(man, 6);
        } else if (man->unkA2 <= 0) {
            func_800EB948(man, 5);
        }
        break;
    case 5:
        func_8012F848(man, 0x328B, 3);
        if (man->unkA4 == 5) {
            man->unkD0++;
            func_800E01A4(man->unkD0);
            if (opp->unkAA < 0x32) {
                func_80017780(opp->unk9E, D_80146360[man->unkD0 - 1]);
            }
            opp->unk94 |= 8;
        }
        func_8012F660(arg0, 0);
        break;
    case 6:
        if (man->unk84 & 1) {
            anim = 0x328C;
            if (man->unkA4 == 1) {
                func_800E14C8();
                if (opp->unkAA < 0x32) {
                    func_80017780(opp->unk9E, 0x49);
                    func_80017780(opp->unk9E, -1);
                }
            }
        } else {
            anim = 0x3287;
        }
        func_8012F848(man, anim, 3);
        func_8012F660(arg0, 0);
        break;
    case 7:
        func_8012F848(man, 0x329C, 3);
        own->unk9C |= 4;
        own->unk9C &= ~0x100;
        if (own->unkE9 & opp->unkE9 & 0x10) {
            func_800E14A8();
        }
        man->unk18++;
        break;
    case 8:
        func_800EBA84(man, man->unk24, 0xE3, 0);
        func_8012F660(arg0, 0);
        break;
    case 9:
        func_8012F848(man, 0x3288, 3);
        func_8012F660(arg0, 0x200);
        break;
    }
}
