#include "common.h"

typedef struct {
    u8 pad0[0x254];
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    u8 pad264[0x98];
    s16 unk2FC;
    u8 pad2FE[0x1A];
} Man;

typedef struct {
    f32 m[4][4];
} Mtx;

typedef struct {
    f32 x, y, z;
    s32 angle;
} Pos;

typedef struct {
    s16 x, y, z, angle;
} Place;

extern Man *D_80106128;
extern s32 D_800F6368;
extern s32 D_80104CE8;
extern s32 D_801056E0;
extern s32 D_80105814;
extern s32 D_80106460[]; /* only [0]; an array element so that it is read again after each store */
extern s32 D_801064B0[];
#ifdef TARGET_PC
/* PC: D_80106642 and D_80106643 are the stick's x and y of the pad record D_80106638 (port_decls.h's PadRecord), the
 * one variable there. */
#define D_80106642 (D_80106638.stickX)
#define D_80106643 (D_80106638.stickY)
#else
extern s8 D_80106642;
extern s8 D_80106643;
#endif
extern s32 D_801066DC;
extern s16 D_8014A6E0[];
extern Place D_8014A7C8[];
void func_80035D50(Mtx *, f32, f32, f32, f32, f32, f32, f32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_80038B20 */
void func_80038B20(Mtx *, f32, f32, f32, f32 *, f32 *, f32 *);
#endif
s32 func_8011ABBC_ovl3(s32, s32, s32);
void func_8011AC58_ovl3(f32 *, f32 *, s32);
void func_8011AD70_ovl3(s32, s32);

/* func_8011B47C_ovl3 - name: moveMenuWrestler(index)
 *
 * Moves menu wrestler `index` for the menu state D_801056E0. In the states where the player turns the wrestlers
 * (-0x14 and below, -0xF, -2) the stick's x (D_80106642, beyond 4 either way) turns it and its y zooms (D_80105814,
 * 0 to 0x80); the wrestler goes to the place this gives (a place of D_8014A7C8 for the states below -0x13, else a
 * fixed path by the zoom), at once while +0x2FC is set, else step by step (func_8011AC58_ovl3, func_8011ABBC_ovl3).
 * State -7 takes a place of D_8014A6E0, state -0xD calls func_8011AD70_ovl3. When the state has just changed
 * (D_800F6368) the angle (+0x260) starts at 0x900 (0x700 for the others in state -0xF) and the zoom at 0.
 *
 * Terms:
 *   menu wrestler  one of the 0x318-byte records at D_80106128 (overlay 1): a wrestler shown in the menus.
 *
 * Worth knowing:
 *   - Only for a wrestler that is shown (D_801064B0[index] >= 0).
 *   - The meanings of the states are inferred.
 */
void func_8011B47C_ovl3(s32 arg0) {
    Pos v;
    Mtx m;
    s32 dx = 0;
    s32 dy = 0;
    s32 state = D_801056E0;
    Man *man = &D_80106128[arg0];
    s32 turn = 0;

    if (state != -1 && D_800F6368 != state) {
        if (state == -0xF) {
            if (arg0 == 0) {
                man->unk260 = 0x900;
            } else {
                man->unk260 = 0x700;
            }
            D_80105814 = 0;
        } else if (state < -0x13) {
            if (D_800F6368 >= -0x13) {
                man->unk260 = 0x900;
            }
            D_80105814 = 0;
        } else if (state == -2 && arg0 == D_80104CE8) {
            man->unk260 = 0x900;
            D_80105814 = 0;
        }
    }
    if (D_801064B0[arg0] >= 0) {
        if (D_801056E0 < -0x13) {
            state = -0x14;
        }
        switch (state) {
        case -0x14:
        case -0xF:
        case -2:
            if (D_80106642 < -4 || D_80106642 > 4) {
                dx = D_80106642;
            }
            if (D_80106643 < -4 || D_80106643 > 4) {
                dy = D_80106643;
            }
            D_80105814 -= dy * 0.2;
            if (D_80105814 < 0) {
                D_80105814 = 0;
            }
            if (D_80105814 > 0x80) {
                D_80105814 = 0x80;
            }
            turn -= dx;
            v.angle = man->unk260 + turn;
            if (state == -0x14) {
                Place *p = &D_8014A7C8[-(D_801056E0 + 0x14)];

                func_80035D50(&m, 0.0f, v.angle * 360 * (1.0 / 4096), 0.0f, 1.0f, p->x, p->y, p->z);
                func_80038B20(&m, p->angle, 0.0f, 0.0f, &v.x, &v.y, &v.z);
            } else if (D_801056E0 == -0xF) {
                if (arg0 != 0) {
                    v.x = D_80105814 * 22 / 128 - 0x39;
                } else {
                    v.x = D_80105814 * -22 / 128 + 0x39;
                }
                v.y = D_80105814 * -24 / 128 + 0x61;
                v.z = D_80105814 * -144 / 128 - 0x380;
            } else {
                v.x = D_80105814 * -10 / 128 + 0x1E;
                v.y = D_80105814 * -15 / 128 + 0x64;
                v.z = D_80105814 * -180 / 128 - 0x2EE;
            }
            if (man->unk2FC != 0) {
                man->unk254 = v.x;
                man->unk258 = v.y;
                man->unk25C = v.z;
                man->unk260 = v.angle;
            } else {
                func_8011AC58_ovl3(&man->unk254, &v.x, 0x1E);
                man->unk260 = func_8011ABBC_ovl3(man->unk260, v.angle, 0x80);
            }
            break;
        case -7:
            man->unk254 = D_8014A6E0[(D_80106460[0] + arg0) * 4 + 0];
            man->unk258 = D_8014A6E0[(D_80106460[0] + arg0) * 4 + 1];
            man->unk25C = D_8014A6E0[(D_80106460[0] + arg0) * 4 + 2];
            man->unk260 = D_8014A6E0[(D_80106460[0] + arg0) * 4 + 3];
            break;
        case -0xD:
            func_8011AD70_ovl3(arg0, D_801066DC);
            break;
        }
    }
}
