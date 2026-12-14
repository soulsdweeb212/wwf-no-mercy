#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                                  /* 0x24 */
typedef struct Man {
    char pad0[0x8];
    s32 unk8;
    char padC[0x8];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x2C];
    s32 unk5C;
    char pad60[0x24];
    u16 unk84;
    char pad86[0x16];
    u16 unk9C;
    char pad9E[0x4];
    s16 unkA2;
    s16 unkA4;
    char padA6[0x2A];
    s16 unkD0;
    char padD2[0x10];
    s8 unkE2;
    char padE3[0x6];
    u8 unkE9;
    char padEA[0xC];
    u8 unkF6;
    char padF7[0x1C1];
    f32 unk2B8;
    char pad2BC[0x1C];
    f32 unk2D8;
    char pad2DC[0x34];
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
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
extern Man D_80159990[4];
void func_800E14A8(void);
void func_800EB948(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EBA84, func_8012C928 and func_8012EAC4 */
void func_800EBA84(Man *, s32, s32, s32);
u16 func_8012C928(Man *, f32, s32, s32);
void func_8012EAC4(s32, f32, Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif

/* state A7: the same for the hold of state 48 */
void func_80135C1C(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    Man *own;
    Man *opp;
    Vec3 v;
    s32 n;

    if (SLOT_PTR(Man, arg0->unk30)->unk14 == 0x48) {
        own = SLOT_PTR(Man, arg0->unk30);
        opp = &D_80159990[own->unk8];
    } else {
        opp = SLOT_PTR(Man, arg0->unk30);
        own = &D_80159990[opp->unk8];
    }
    man->unkF6 &= ~2;
    if (man->unk84 & 4) {
        man->unk18 = 8;
    }
    switch (man->unk18) {
    case 0:
        if (SLOT_PTR(Move, own->unk310)->unk20 & 0x800000) {
            man->unk5C = 0x3294;
        } else {
            man->unk5C = 0x328D;
            man->unkF6 |= 4;
        }
        man->unkD0 = 0;
        if (own->unk9C & 0x200) {
            func_800EB948(man, 6);
            break;
        }
        if ((man->unkF6 & 4) && man->unkE2 != 2) {
            func_8012F848(man, 0x2F88, 3);
            func_800EBA84(man, man->unk24, 0xE3, 0);
            if (man->unkA2 > 0) {
                break;
            }
        }
        func_800EB948(man, 1);
        break;
    case 1:
        man->unkF6 |= 8;
        man->unk2D8 = man->unk2B8;
        func_800EBA84(man, man->unk24, 0xE3, 0);
        if (own->unk9C & 0x200) {
            func_800EB948(man, 6);
            break;
        }
        func_8012F848(man, man->unk5C, 3);
        if (man->unkA2 <= 0) {
            func_800EB948(man, 2);
        }
        break;
    case 2:
        man->unkF6 |= 2;
        func_8012F848(man, man->unk5C + 1, 3);
        func_800EBA84(man, man->unk24, 0xE3, 0);
        if (arg0->unk22 & 2) {
            if (own->unk9C & 0x200) {
                n = 6;
            } else if (man->unkD0 < 2) {
                n = 3;
            } else {
                n = 4;
            }
            func_800EB948(man, n);
        } else if ((arg0->unk22 & 0xEF3F) || arg0->unk14 || (own->unk9C & 0x20)) {
            func_800EB948(man, 5);
        }
        break;
    case 3:
        func_8012F848(man, man->unk5C + 5, 3);
        if (own->unk9C & 0x20) {
            func_800EB948(man, 5);
            return;
        }
        if (man->unkA2 <= 0) {
            man->unkD0++;
            func_800EB948(man, 2);
        }
        break;
    case 4:
        func_8012F848(man, man->unk5C + 6, 3);
        if (man->unkA4 == 1) {
            own->unk9C = 0x408;
        }
        func_8012F660(arg0, 0);
        break;
    case 5:
        func_8012F848(man, man->unk5C + 3, 3);
        func_8012F660(arg0, 0);
        break;
    case 6:
        if (man->unkF6 & 8) {
            n = man->unk5C + 2;
        } else if (man->unkE2 == 2) {
            n = 0x328F;
        } else {
            n = 0x3296;
        }
        func_8012F848(man, n, 3);
        own->unk9C |= 4;
        own->unk9C &= ~0x200;
        if (own->unkE9 & opp->unkE9 & 0x10) {
            func_800E14A8();
        }
        man->unk18++;
        break;
    case 7:
        func_800EBA84(man, man->unk24, 0xE3, 0);
        func_8012F660(arg0, 0);
        break;
    case 8:
        func_8012F848(man, man->unk5C + 4, 3);
        func_8012F660(arg0, 0x200);
        break;
    }
    if ((man->unkF6 & 2) && man->unk2B8 > man->unk2D8) {
        func_8012EAC4(man->unk24, 0.25f, &v);
        func_80131BD0(man, &v);
    }
    func_8012C928(man, 4.0f, 0, 0xFFFFE);
}
