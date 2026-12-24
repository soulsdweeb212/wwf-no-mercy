#include "common.h"

typedef struct {
    u8 pad0[0x252];
    u16 unk252;
    f32 unk254;
    f32 unk258;
    f32 unk25C;
    s32 unk260;
    s16 unk264;
    s16 unk266;
    s16 unk268;
    u16 unk26A;
    s16 unk26C;
    s16 unk26E;
    u8 pad270[0x82];
    s16 unk2F2;
    s16 unk2F4;
    s16 unk2F6;
    s16 unk2F8;
    s16 unk2FA;
    s16 unk2FC;
    s16 unk2FE;
    s16 unk300;
    u16 unk302;
    u8 pad304[4];
    s32 unk308;
    s16 unk30C;
    u8 pad30E[0xA];
} Man;

typedef struct {
    u8 unk0[0x2A];
} Unk80106380;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_80011A54 */
s16 func_80011A54(s16);
#endif
void func_80012994(s16, s16, s16);
void func_8001A5C4(s16, Unk80106380 *);
s32 func_80036110(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800E609C_ovl1 */
s32 func_800E609C_ovl1(Man *, s16);
#endif
void func_800E6AB8_ovl1(s32);
void func_8011AC08_ovl3(s32, s32);
void func_8011B47C_ovl3(s32);
extern s32 D_800F6350;
extern s32 D_800F6364;
extern s32 D_80104CE8;
extern s32 D_801056E0;
extern Man *D_80106128;
extern Unk80106380 D_80106380[];
extern s32 D_80106620[];

/* func_8011B9E8_ovl3 - name: runMenuWrestler(index, wrestler, costume)
 *
 * Updates menu wrestler `index` for a frame: places it (func_8011B47C_ovl3), stores the wrestler (+0x268) and costume
 * (+0x26E), lets overlay 1 move it (func_800E6AB8_ovl1, repeated while +0x2FC is set when D_800F6350 is), chooses its
 * animation by the menu (D_801056E0: -2 a taunt every ninth turn, picked at random, -7 a fixed one), and when it is
 * shown again (+0x308 == 0x80) loads the animation (func_800E609C_ovl1, func_80011A54, func_80012994). A wrestler
 * below 0 hides it (+0x308 = 0x80).
 *
 * Terms:
 *   menu wrestler  one of the 0x318-byte records at D_80106128 (overlay 1): a wrestler shown in the menus.
 *
 * Worth knowing:
 *   - Overlay 1's func_800E6EBC_ovl1 calls it for each of the four wrestlers with D_801064B0[i] and D_80106660[i].
 *   - "Taunt" for animations 0xE3 to 0xE5 is inferred.
 */
void func_8011B9E8_ovl3(s32 arg0, s32 arg1, s32 arg2) {
    Man *man = &D_80106128[arg0];

    func_8011B47C_ovl3(arg0);
    man->unk268 = arg1;
    man->unk26E = arg2;
    if (D_800F6350 != 0) {
        while (TRUE) {
            D_800F6364 = 0;
            func_800E6AB8_ovl1(arg0);
            if (man->unk2FC == 0) {
                break;
            }
        }
    } else {
        func_800E6AB8_ovl1(arg0);
    }
    switch (D_801056E0) {
    case -2:
        man->unk300 = 2;
        if (man->unk26A & 0x1F00) {
            man->unk2FE = -5;
        } else if (arg0 == D_80104CE8) {
            if (man->unk2FC == 0 && !(man->unk308 & 0x80)) {
                if (man->unk2F6 >= man->unk2FA) {
                    if (man->unk2FE == 0xE2 && (man->unk252 & 1)) {
                        man->unk300 = 0;
                        man->unk2FE = -8;
                    } else {
                        s32 *p = D_80106620;

                        p += arg0;
                        (*p)++;
                        if (*p >= 9) {
                            *p = 0;
                        }
                        if (*p == 8) {
                            switch (func_80036110() % 3) {
                            case 0:
                                man->unk2FE = 0xE3;
                                break;
                            case 1:
                                man->unk2FE = 0xE4;
                                break;
                            case 2:
                                man->unk2FE = 0xE5;
                                break;
                            }
                        } else {
                            if (man->unk2FE != -1) {
                                func_8011AC08_ovl3(arg0, 0);
                            }
                            man->unk2FE = -1;
                        }
                    }
                }
            } else {
                D_80106620[arg0] = 0;
                man->unk2FE = -1;
            }
        } else {
            man->unk2FE = -1;
        }
        break;
    case -7:
        man->unk2FE = 0x3089;
        man->unk300 = 0;
        man->unk2F6 = 0;
        break;
    default:
        man->unk2F6 = 0;
        break;
    }
    if (man->unk2F2 != man->unk2FE) {
        man->unk2F2 = man->unk2FE;
        man->unk2F6 = 0;
        man->unk302 = man->unk2F4;
    }
    if (arg1 < 0 || man->unk266 < 0) {
        man->unk308 = 0x80;
    } else if (man->unk2FC == 0) {
        if (man->unk308 == 0x80) {
            func_8001A5C4(arg0, &D_80106380[arg0]);
            man->unk2F4 = func_800E609C_ovl1(man, man->unk2F2);
            man->unk2FA = func_80011A54(man->unk2F4);
            if (D_801056E0 == -13 && arg0 != 0) {
                man->unk2F6 = D_80106128->unk2F6;
            } else {
                man->unk2F6 = 0;
            }
            man->unk2F8 = man->unk2F6;
            func_80012994(arg0, man->unk2F4, man->unk2F6);
            man->unk30C = 1;
        }
        if (D_801056E0 == -8 || D_801056E0 == -10) {
            man->unk308 = 4;
        } else {
            man->unk308 = 0;
        }
    }
}
