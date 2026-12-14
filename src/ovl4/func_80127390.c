#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;                         /* 0x24 */
typedef struct Man {
    char pad0[0x14];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0x48];
    s32 unk78;
    char pad7C[0x8];
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    char pad8C[0x10];
    u16 unk9C;
    s16 unk9E;
    char padA0[0x2];
    s16 unkA2;
    char padA4[0xE];
    s16 unkB2;
    char padB4[0x1C];
    s16 unkD0;
    char padD2[0x1E];
    u8 unkF0;
    char padF1[0x1B];
    s32 unk10C;
    char pad110[0x200];
    SLOT_OF(Move) unk310;
    char pad314[0x44];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x1C];
    u16 unk20;
    char pad22[0xA];
    SLOT_OF(Man) unk2C;
    SLOT_OF(Man) unk30;
} Task;
typedef struct Place {
    Vec3 offset;
    s32 unkC;
    s32 angle;
    s32 unk14;
} Place;                        /* 0x18 */

extern Place D_80159290[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB5E0 */
void func_800EB5E0(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB760 */
void func_800EB760(Man *);
#endif
void func_800EC880(Man *, s32);
void func_800EC8EC(Man *, Man *);
void func_800ED6E8(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80112074 */
void func_80112074(Man *, Man *);
#endif
void func_80127DCC(Man *, Man *);
s32 func_801281FC(Task *);
s16 func_80128328(Man *, Man *);
void func_8012835C(Task *, Place *);
s32 func_80128770(Task *);
s32 func_8012888C(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C9B0 and func_8012E13C */
void func_8012C9B0(Man *, Man *, s32, f32, s32, s32);
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012FFF0 */
void func_8012FFF0(Man *);
#endif
s32 func_80130878(Man *, s32);

/* state 51: the man who holds another */
void func_80127390(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 result;
    s32 anim;

    man->unk8A |= 0x2000;
    switch (man->unk18) {
    case 0:
        man->unkF0 &= 0xF0;
        func_80127DCC(man, SLOT_PTR(Man, arg0->unk30));
        man->unk18++;
        /* fall through */
    case 1:
        if (func_801281FC(arg0)) {
            if (man->unk78 & 0x200000) {
                man->unk18 = 8;
            } else if ((man->unk78 & 0x240) == 0x240 || (man->unk78 & 0x140) == 0x140) {
                man->unk18 = 4;
            } else {
                man->unk18++;
            }
        }
        break;
    case 2:
        if (!(man->unk84 & 1)) {
            man->unk84 |= 1;
            D_80159290[man->unk9E].offset.x = 0.0f;
            D_80159290[man->unk9E].offset.y = 0.0f;
            if (man->unk78 & 0x80) {
                D_80159290[man->unk9E].offset.z = 53.5f;
            } else {
                D_80159290[man->unk9E].offset.z = 73.5f;
            }
            D_80159290[man->unk9E].angle = func_8012E13C(man->unk10C, 0x800);
            man->unkD0 = 0;
        }
        func_8012835C(arg0, &D_80159290[man->unk9E]);
        result = func_80128770(arg0);
        if (result != 0) {
            switch (result) {
            case 1:
                man->unk18++;
                break;
            case 2:
                man->unk18 = 7;
                man->unk9C |= 1;
                break;
            }
        }
        break;
    case 3:
        man->unk18++;
        /* fall through */
    case 4:
        man->unk9C |= 2;
        result = func_8012888C(arg0);
        if (result != 0) {
            if (result == 2) {
                man->unk9C &= 0xFFFD;
                man->unk18 -= 2;
            }
            if (result == 3) {
                man->unk9C |= 4;
                func_8012F848(man, func_80130878(SLOT_PTR(Man, arg0->unk30), 1), 1);
            }
            if (result == 4) {
                man->unk18 = 10;
                man->unk9C |= 8;
            }
        } else if ((man->unk78 & 0x100) && (SLOT_PTR(Move, man->unk310)->unk20 & 0x100000)) {
            func_8012F848(man, (man->unk78 & 0x80) ? 0x2F45 : 0x2F43, 1);
            man->unk18++;
        } else {
            man->unk18 = 6;
        }
        break;
    case 5:
        if (man->unkA2 == 1) {
            man->unk18++;
        }
        break;
    case 6:
        if (man->unk78 & 0x180) {
            func_8012F848(man, func_80130878(man, 0), 1);
        } else {
            func_8012F848(man, func_80130878(man, 0), 3);
        }
        func_800EB5E0(man, 0x55);
        break;
    case 7:
        if (!(man->unk78 & 0x700)) {
            func_8012C9B0(man, SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 0, 2);
        }
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            func_800EB760(man);
            if (man->unk78 & 0x200) {
                func_8012F848(man, 0x30F3, 3);
                man->unk18 = 9;
            } else {
                func_800ED6E8(man);
            }
        }
        break;
    case 8:
        if (man->unkA2 <= 0) {
            func_800EC880(man, 0);
            func_800EC8EC(man, man);
            func_80112074(SLOT_PTR(void, arg0->unk30), man);
            func_8012FFF0(man);
            func_8012F848(man, 0x2E86, 1);
        }
        break;
    case 9:
        func_8012F660(arg0, 0x200);
        break;
    case 10:
        func_8012F848(man, (man->unk78 & 0x80) ? 0x2E9D : 0x2E99, 2);
        man->unk9C &= 0xFFF5;
        man->unk84 &= 0xFFFE;
        if (man->unk84 & 4) {
            man->unk84 |= 8;
        } else {
            man->unk84 |= 4;
        }
        man->unk18++;
        break;
    case 11:
        func_8012C9B0(man, SLOT_PTR(Man, arg0->unk30), 0, 1.0f, 0, 2);
        if (man->unkA2 <= 0) {
            func_8012FFF0(man);
            if (man->unk78 & 0x80) {
                man->unk78 &= ~0x80;
                anim = 0x2E81;
            } else {
                man->unk78 |= 0x80;
                anim = 0x2E85;
            }
            func_8012F848(man, anim, 1);
            man->unkB2 = func_80128328(man, SLOT_PTR(Man, arg0->unk30));
            man->unk18 = 2;
        }
        break;
    }
}
