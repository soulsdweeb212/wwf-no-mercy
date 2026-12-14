#include "common.h"

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef struct Timer {
    s32 a;
    s32 b;
    s32 c;
} Timer;
typedef struct Looks {
    char pad0[0x40];
} Looks;
typedef struct Setup {
    char pad0[0x114];
} Setup;
typedef struct Entry {
    s16 x;
    s16 z;
    s16 angle;
} Entry;
typedef struct Man {
    char pad0[0xC];
    s32 unkC;
    char pad10[0x4];
    s32 unk14;
    s32 unk18;
    char pad1C[0x8];
    s32 unk24;
    char pad28[0x4];
    s32 unk2C;
    char pad30[0x50];
    u16 unk80;
    u16 unk82;
    u16 unk84;
    char pad86[0xA];
    u16 unk90;
    char pad92[0xC];
    s16 unk9E;
    char padA0[0x2];
    s16 unkA2;
    char padA4[0xE];
    s16 unkB2;
    char padB4[0x1C];
    s16 unkD0;
    char padD2[0x6];
    s16 unkD8;
    char padDA[0xE];
    s8 unkE8;
    u8 unkE9;
    char padEA[0x7];
    u8 unkF1;
    char padF2[0x6];
    u8 unkF8;
    char padF9[0x3];
    Vec3 unkFC;
    char pad108[0x4];
    s32 unk10C;
    char pad110[0x178];
    Vec3 unk288;
    char pad294[0x24];
    f32 unk2B8;
    char pad2BC[0x9C];
} Man;                                  /* 0x358 */
typedef struct Task {
    s32 unk0;
    char pad4[0x20];
    u16 unk24;
    char pad26[0x6];
    SLOT_OF(Man) unk2C;
} Task;
extern s32 D_80097EC0;
#ifdef TARGET_PC
/* PC: D_80097FE2 is inside the object at D_80097FE0. A variable of its own would be other memory, and
 * the compiler takes two names for two objects, so the PC goes through that object. */
extern u8 D_80097FE0[];
#define D_80097FE2 (D_80097FE0 + 0x2)
#else
extern u8 D_80097FE2[];
#endif
extern u8 D_8009FE70[];
extern s32 D_800A9950;
extern Entry D_8014638C[];
extern s32 D_80146350[];
extern u16 D_801465C8[];
extern s16 D_801465D0[];
extern Timer D_80159260;
extern s16 D_801594D2;
extern s16 D_8015961C[];
extern s32 D_80159628;
extern Man D_80159990[];
extern u8 D_8016B599;
extern u16 D_8016B650;
extern s16 D_8016B920[];

void func_800159FC(s16, s16);
s16 func_80015AAC(s16, s16, s32);
void func_800DB8AC(s16, s16);
void func_800E07EC(void);
void func_800E07FC(s16);
void func_800E1930(s16);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E22D8 */
s16 func_800E22D8(s16, u16);
#endif
s32 func_800ECA54(s32);
void func_80114CC4(Man *, s32, s32);
void func_80114DBC(s32, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D05C */
void func_8011D05C(Man *, s32);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8011D100 */
void func_8011D100(Man *, s32);
#endif
f32 func_8011E128(s32);
void func_80120560(Man *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012C00C and func_8012C928 */
s32 func_8012C00C(Man *, f32);
u16 func_8012C928(Man *, f32, s32, s32);
#endif
s32 func_8012E0DC(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012E13C */
s32 func_8012E13C(s32, s32);
#endif
s32 func_8012E294(s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EAC4 */
void func_8012EAC4(s32, f32, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012EE14 */
void func_8012EE14(Vec3 *, Vec3 *, Vec3 *);
#endif
s32 func_8012F660(Task *, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8012F848 */
void func_8012F848(Man *, s32, s32);
#endif
s32 func_80130364(Task *, s32, s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131BD0 */
void func_80131BD0(Man *, Vec3 *);
#endif
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80131C40 */
f32 func_80131C40(Man *, s32);
#endif
s32 func_80138E30(Timer *, s32);
void func_80138E80(Timer *, s32, s32);
void func_8013CB38(s32, Setup *);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_8013CBAC */
void func_8013CBAC(s32, Setup *, Looks *);
#endif

/* state A3: a new man is loaded and walks in */
void func_8011D848(Task *task) {
    Man *man = SLOT_PTR(Man, task->unk2C);
    Vec3 move;
    s32 place;
    s32 done;

    man->unk80 |= 1;
    if ((D_8016B599 & 0x40) && man->unk18 < 8) {
        D_8016B650 = 0;
        return;
    }
    if (D_8016B650 & (D_801465C8[man->unk9E] ^ 0xF)) {
        man->unk90 &= 0xFFEF;
        return;
    }
    D_8016B650 |= D_801465C8[man->unk9E];
    if (man->unk18 >= 8) {
        D_8016B650 |= 0x800;
    }
    if (!(D_8016B599 & 0x40) && !(D_80097EC0 & 0x21000) && D_80159628 < 10) {
        if (man->unk18 >= 13) {
            D_801594D2 = D_80146350[man->unk9E] | 0x21;
        } else if (man->unk18 >= 7) {
            D_801594D2 = D_80146350[man->unk9E] | 0x24;
        }
    }
    switch (man->unk18) {
    case 0:
        if (man->unk90 & 0x10) {
            man->unkD0 = 0x55;
            man->unk18++;
        } else {
            man->unk18 = 2;
        }
        break;
    case 1:
        if (--man->unkD0 < 0) {
            man->unk18++;
        }
        break;
    case 2:
        func_800E07FC(10);
        func_80138E80(&D_80159260, 0, 0);
        man->unk18++;
        break;
    case 3:
        if (func_80138E30(&D_80159260, 30)) {
            func_800E07FC(10 - D_80159260.b);
            if (D_80159260.b == 10) {
                man->unk18++;
            }
        }
        break;
    case 4:
        if (man->unkA2 <= 0) {
            man->unk18++;
        }
        break;
    case 5:
        if (func_800E22D8(man->unkD8, man->unkE8)) {
            func_80138E80(&D_80159260, 0, 0);
            man->unk18++;
        } else {
            func_80138E80(&D_80159260, 0, 3);
            man->unk18 = 7;
        }
        break;
    case 6:
        if (func_80138E30(&D_80159260, 30) && D_80159260.b == 3) {
            if (D_80159628 < 10) {
                man->unk18 = 8;
            } else {
                man->unk18++;
            }
        }
        break;
    case 7:
        if (func_80138E30(&D_80159260, 30) && D_80159260.b == 6) {
            man->unk84 |= 1;
            func_800DB8AC(-1, 0);
            man->unk18++;
        } else {
            func_800DB8AC(man->unkD8, man->unkE8);
        }
        break;
    case 8:
        func_800159FC(man->unk9E, 0);
        func_8013CB38(man->unk9E, (Setup *) (D_80097FE2 + 0xBA) + man->unkF8);
        man->unk18++;
        break;
    case 9:
        func_8013CBAC(man->unk9E, (Setup *) (D_80097FE2 + 2) + man->unkF8, (Looks *) (D_8009FE70 + 8) + man->unk9E);
        man->unk18++;
        break;
    case 10:
        func_80114DBC(man->unk9E, man->unkD8, 1);
        man->unk18++;
        break;
    case 11:
        if (func_800ECA54(man->unk9E)) {
            man->unk18++;
        }
        break;
    case 12:
        if (!func_80015AAC(man->unk9E, man->unkD8, man->unkE8)) {
            func_800E1930(man->unk9E);
            man->unk18++;
        }
        break;
    case 13:
        func_800E07EC();
        func_800159FC(man->unk9E, 1);
        D_80159990[man->unkC].unkC = man->unk9E;
        if (D_80097EC0 & 0x21000) {
            func_8011D05C(man, 100);
            func_8011D100(man, 5);
            man->unkF1 |= 2;
            if (!(D_80097EC0 & 0x400000)) {
                man->unkE9 |= 8;
            }
        }
        if (D_80159628 < 10) {
            man->unkFC.x = 0.0f;
            man->unkFC.z = D_801465D0[D_80159628];
            man->unk10C = 0x800;
        } else {
            if (D_80159628 < 20) {
                place = D_80159628 + 1;
            } else if (D_80159628 >= 21) {
                place = D_80159628;
            } else {
                place = 25;
            }
            man->unkFC.x = D_8014638C[place].x;
            man->unkFC.z = D_8014638C[place].z;
            man->unk10C = D_8014638C[place].angle;
            func_8012EAC4(func_8012E13C(man->unk10C, 0x800), 30.0f, &move);
            func_8012EE14(&man->unkFC, &move, &man->unkFC);
        }
        man->unk82 = 4;
        man->unkFC.y = func_8011E128(man->unk9E);
        func_8012F848(man, func_80130364(task, 5, 0), 0);
        func_8012EAC4(man->unk10C, func_80131C40(man, 8) * 1.25, &man->unk288);
        man->unkB2 = 0;
        man->unk18++;
        break;
    case 14:
        func_80131BD0(man, &man->unk288);
        man->unkFC.y = func_8011E128(man->unk9E);
        if (++man->unkB2 == 5) {
            func_80120560(man);
            if (!(D_80097EC0 & 0x21000)) {
                D_8016B920[man->unk9E] = man->unkD8;
                D_8015961C[man->unk9E] = man->unkE8;
                func_80114CC4(man, man->unkD8, man->unkE8);
            }
            man->unk18++;
        }
        break;
    case 15:
        man->unkB2++;
        if (!(D_80097EC0 & 0x21000) && !(man->unk84 & 1)) {
            if (man->unkB2 >= 6 && man->unkB2 < 0x5F) {
                func_800DB8AC(man->unkD8, man->unkE8);
            }
            if (man->unkB2 >= 0x5F) {
                func_800DB8AC(-1, 0);
                man->unk84 |= 1;
            }
        }
        func_80131BD0(man, &man->unk288);
        man->unkFC.y = func_8011E128(man->unk9E);
        if (D_80159628 < 10) {
            if (!(D_800A9950 & 0x400) && func_8012C00C(man, 4.0f) != -1) {
                func_8012F848(man, func_80130364(task, 6, 0), 3);
                man->unk18++;
            } else if (man->unkFC.z < 320.0) {
                man->unk82 = 1;
                func_8012F848(man, 0x2E4D, 3);
                man->unk18++;
            }
        } else {
            done = func_8012C00C(man, 4.0f) != -1;
            if (func_8012C928(man, 1.0f, 0, 2)) {
                done = 1;
            }
            if (func_8012E0DC(func_8012E294(man->unk10C, man->unk24)) >= 0xAB) {
                done = 1;
            }
            if (man->unk2B8 < 400.0) {
                done = 1;
            }
            if (done) {
                func_8012F848(man, func_80130364(task, 6, 0), 3);
                man->unk18++;
            }
        }
        break;
    case 16:
        if (func_8012F660(task, 0)) {
            func_800E22D8(-1, 0);
            D_8016B650 = D_8016B650 & ~D_801465C8[man->unk9E] & 0xF7FF;
            if (D_80097EC0 & 0x4000) {
                man->unkF1 |= 0x10;
            }
        }
        break;
    }
}
