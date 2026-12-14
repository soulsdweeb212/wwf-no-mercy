#include "common.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct Looks {
    char pad0[0x34];
    u8 unk34;
} Looks;
typedef struct Move {
    char pad0[0x20];
    s32 unk20;
} Move;
typedef struct Man {
    s32 unk0;
    char pad4[0x10];
    s32 unk14;
    s32 unk18;
    char pad1C[0x4];
    s32 unk20;
    char pad24[0x8];
    s32 unk2C;
    char pad30[0x4];
    s32 unk34;
    char pad38[0x48];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0x4];
    u16 unk8A;
    u16 unk8C;
    char pad8E[0x6];
    u16 unk94;
    char pad96[0xC];
    s16 unkA2;
    s16 unkA4;
    char padA6[0xC];
    s16 unkB2;
    s16 unkB4;
    char padB6[0x16];
    s16 unkCC;
    char padCE[0x2];
    s16 unkD0;
    char padD2[0x17];
    u8 unkE9;
    char padEA[0xA];
    u8 unkF4;
    char padF5[0x17];
    s32 unk10C;
    char pad110[0x1D4];
    SLOT_OF(Looks) unk2E4;
    char pad2E8[0x4];
    u8 unk2EC;
    char pad2ED[0x9];
    u8 unk2F6;
    char pad2F7[0x11];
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
    SLOT_OF(Man) unk34;
} Task;
extern s32 D_80097EC0;
extern s32 D_800A9950;
extern s32 D_8014D1F8[4];
extern s32 D_8014D208[4];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800EB6D4 and func_800EC698 */
void func_800EB6D4(Man *, s32);
void func_800EC698(Man *, s32, s32);
#endif
void func_800EC8EC(Man *, Man *);
s32 func_800ED9C4(void);
void func_800EDA98(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011CF9C */
void func_8011CF9C(Man *, Man *, Man *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(Man *, s32);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130878(Man *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80134420 */
void func_80134420(Man *, Man *, s32);
#endif
s32 func_801356A4(Man *, s32);
s32 func_80137D90(Man *);
void func_80137FD0(Man *);
s32 func_801380F8(Man *);
s32 func_801382BC(Task *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013A738 */
s32 func_8013A738(Man *, Man *);
#endif
void func_80141880(Man *, s32);
void func_8014291C(Man *, s32, s32);

/* state 0A */
void func_8013A9D4(Task *arg0) {
    Man *man = SLOT_PTR(Man, arg0->unk2C);
    s32 n;
    s32 anim;
    s32 move;
    s32 state;

    func_80137FD0(man);
    switch (man->unk18) {
    case 0:
        func_80141880(man, 0);
        if (man->unk82 & 2) {
            man->unk84 |= 1;
            if (man->unk8A & 4) {
                n = 4;
                anim = (man->unk8A & 0x1000) ? 0x2F3F : 0x2F3D;
            } else {
                n = 5;
                anim = (man->unk8A & 0x1000) ? 0x2F40 : 0x2F3E;
            }
            man->unkD0 = n;
            man->unk8A &= ~0x1000;
            func_8012F848(man, anim, 3);
            man->unk18 = 2;
            break;
        }
        man->unk84 |= 1;
        func_800EC698(man, arg0->unk0, man->unk308);
        n = (SLOT_PTR(Move, man->unk310)->unk20 & 8) ? 0 : 2;
#ifdef TARGET_PC
        /* PC: the number at +0x34 has 32 bits, and the N64 reads its highest byte through a field at +0x34. */
        n += (*(u32 *)&SLOT_PTR(Looks, man->unk2E4)->unk34 >> 24) & 1;
#else
        n += SLOT_PTR(Looks, man->unk2E4)->unk34 & 1;
#endif
        man->unkD0 = n;
        func_8012F848(man, n + 0x2F34, 2);
        if (SLOT_PTR(Man, arg0->unk30)->unk80 & 8) {
            SLOT_PTR(Man, arg0->unk30)->unkB4 += man->unk2EC;
        }
        func_80134420(man, NULL, 0);
        man->unk18++;
    case 1:
        if (arg0->unk22 & 0x10) {
            man->unk84 |= 2;
        }
        if (arg0->unk14) {
            man->unk84 |= 4;
        }
        if (func_801356A4(man, 0)) {
            if (man->unk84 & 1) {
                man->unk18++;
            } else {
                man->unk18 = 5;
            }
        }
        break;
    case 2:
        man->unkF4 |= 1;
        if (arg0->unk22 & 0x10) {
            man->unk84 |= 2;
        }
        if (arg0->unk14) {
            man->unk84 |= 4;
        }
        if (man->unkA2 <= 0) {
            switch (man->unkD0) {
            case 0:
            case 1:
                man->unk10C = D_8014D1F8[man->unkCC];
                break;
            case 2:
            case 3:
            case 4:
            case 5:
                man->unk10C = D_8014D208[man->unkCC];
                break;
            }
            func_8012F848(man, 0x2F3C, 1);
            man->unkB2 = 0;
            man->unk80 |= 1;
            man->unk18++;
        }
        break;
    case 3:
        man->unkF4 |= 2;
        man->unk80 |= 4;
        man->unk82 |= 0x800;
        man->unk8A |= 0x100;
        if (func_800ED9C4()) {
            man->unk84 |= 2;
        }
        if (arg0->unk22 & 0x10) {
            man->unk84 |= 2;
        }
        if (arg0->unk14) {
            man->unk84 |= 4;
        }
        if (!(man->unk84 & 2)) {
            if ((man->unk84 & 4) && man->unkB2 < 0x96) {
                man->unk84 &= ~4;
                func_800EC698(man, arg0->unk0, 0xE9);
                func_8012F848(man, func_80130878(man, 0), 1);
                func_8011D100(man, 5);
                man->unk8C &= ~0x80;
                func_800EDA98(arg0);
                man->unk18 = 6;
                break;
            }
            if ((arg0->unk22 & 0x28) && !(man->unkE9 & 0x10)) {
                if (func_801382BC(arg0)) {
                    break;
                }
                if (func_801380F8(man)) {
                    break;
                }
            }
            if (arg0->unk20 & 0xC004) {
                if (++man->unkB2 < 0x96) {
                    break;
                }
            }
        }
        if (!func_80137D90(man) && (SLOT_PTR(Man, arg0->unk30)->unk82 & 1)) {
            man->unk84 |= 2;
        }
        if ((SLOT_PTR(Man, arg0->unk2C)->unk94 & 1) && (SLOT_PTR(Man, arg0->unk30)->unk82 & 1)) {
            man->unk84 |= 2;
        }
        if (((D_800A9950 & 0x400) || (D_80097EC0 & 0x10000)) && (SLOT_PTR(Man, arg0->unk30)->unk82 & 0x406) && (man->unkE9 & 0x14)) {
            man->unk84 |= 2;
        }
        if (man->unk84 & 2) {
            switch (man->unkD0) {
            case 0:
            case 1:
                anim = 0x2F3A;
                break;
            case 2:
            case 3:
                anim = 0x2F39;
                break;
            case 4:
                anim = 0x2F42;
                break;
            case 5:
                anim = 0x2F41;
                break;
            }
            func_8012F848(man, anim, 1);
            man->unk18++;
        } else {
#ifdef TARGET_PC
            move = func_8013A738((struct A_8013A738 *)man, SLOT_PTR(void, arg0->unk30));
#else
            move = func_8013A738(man, arg0->unk30);
#endif
            if (move != 0) {
                func_800EC698(man, arg0->unk0, move);
                switch (move) {
                case 0x100:
                case 0x101:
                    state = 0x79;
                    break;
                case 0x107:
                case 0x108:
                    state = 0x7A;
                    break;
                case 0x105:
                case 0x106:
                    state = 0x7B;
                    break;
                case 0x117:
                    state = 0x7C;
                    break;
                case 0x118:
                    state = 0x7D;
                    break;
                }
                func_800EB6D4(man, state);
            } else {
                man->unk84 |= 2;
            }
        }
        break;
    case 4:
        man->unkF4 |= 4;
        if (man->unkA4 < man->unk2F6) {
            man->unk80 |= 4;
            man->unk82 |= 0x800;
        }
        func_8012F660(arg0, 0);
        break;
    case 5:
        func_8012F660(arg0, 0x4A);
        break;
    case 6:
        man->unkF4 |= 8;
        man->unk80 |= 4;
        man->unk82 |= 0x800;
        man->unkB2++;
        func_8014291C(man, 0, 1);
        if (arg0->unk22 & 0x10) {
            man->unk84 |= 2;
        }
        if (man->unkA2 <= 0) {
            man->unk8C |= 0x80;
            func_800EC8EC(SLOT_PTR(Man, arg0->unk2C), SLOT_PTR(Man, arg0->unk2C));
            func_8011CF9C(SLOT_PTR(void, arg0->unk2C), SLOT_PTR(void, arg0->unk30), SLOT_PTR(void, arg0->unk2C));
            func_8012F848(man, 0x2F3C, 1);
            man->unk18 = 3;
        }
        break;
    }
}
