#include "common.h"

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s16);
#endif
void func_80017444(s32);
void func_800176E8(s32);
void func_80018210(s32);
void func_80018218(void);
s16 func_80018220(s32);
void func_80018240(void);
void func_80018248(void);
void func_8001B3E4(s32);
void func_8001E7A4(s32);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_800DD5A4_ovl1 */
void func_800DD5A4_ovl1(s32, s32, s32, s32, s32);
#endif
void func_800DD668_ovl1(s32, s32, s32);
void func_800E1FE0_ovl1(s32, s32);
void func_800E61FC_ovl1(s32, s32, s32, s32, s32, s32);
s32 func_800E87E0_ovl1(s32, s32);
s32 func_800E8A14_ovl1(s32);
void func_80108910_ovl2(void);
void func_80108954_ovl2(void);
#ifndef TARGET_PC /* on PC, port_decls.h declares func_801089B4_ovl2 */
s32 func_801089B4_ovl2(s32);
#endif
void func_801089E8_ovl2(s32);
void func_80108E28_ovl2(s32);
void func_80108FF4_ovl2(s32);
void func_80109174_ovl2(void);
void func_80109418_ovl2(void);
s32 func_80109AB8_ovl2(void);
void func_80109CDC_ovl2(void);
void func_80109DA8_ovl2(void);
void func_8010A7CC_ovl2(s32);
void func_8010A860_ovl2(void);
void func_8010A948_ovl2(void);
void func_8010AC9C_ovl2(s32);
void func_8010AD20_ovl2(s32);
s32 func_8010AD7C_ovl2(void);
void func_8010AE7C_ovl2(s32);
void func_8010AEE4_ovl2(void);
void func_8010B298_ovl2(void);
s32 func_8010B454_ovl2(void);
void func_8010B5BC_ovl2(void);
void func_8010B6A4_ovl2(void);
void func_8010B6F0_ovl2(void);
void func_8010C998_ovl2(s32);
void func_8011B674_ovl2(void);
void func_8011DC30_ovl2(s32);
void func_8011E304_ovl2(s32, s32, s32, s32);
void func_8011E3AC_ovl2(s32, s32);
extern s32 D_800457A0;
extern s16 D_800457A6;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80047EB0 */
extern s16 D_80047EB0;
#endif
extern s32 D_8009ED18;
extern s32 D_8009ED1C;
extern s16 D_8009EDD4;
extern s32 D_800A10D4;
extern s32 D_800A872C;
extern s32 D_800A93C4;
extern s32 D_800A9418;
#ifdef TARGET_PC
/* PC: D_800A957C is the field +0x104 of the record D_800A9478 (port_decls.h, MatchRules), the only variable there. */
extern MatchRules D_800A9478;
#define D_800A957C D_800A9478.unk104
#else
extern s32 D_800A957C;
#endif
extern u8 D_800BD5A0;
extern s32 D_80104D24;
extern s32 D_801056CC;
extern s32 D_801056D0;
#ifdef TARGET_PC
/* PC: overlay 5 writes four s32s from D_801056E0 (its scene's unk4C0, func_80107200_ovl5), so D_801056E0 is one
 * object of 0x10 bytes and D_801056EC is its fourth (pc_rules 3.8). */
extern s32 D_801056E0[4];
#define D_801056EC (D_801056E0[3])
#else
extern s32 D_801056E0;
extern s32 D_801056EC;
#endif
extern s32 D_80105814;
extern s32 D_80106138;
extern s32 D_80106260;
extern s32 D_80106464;
extern s32 D_801064B0[4];
extern s32 D_80106518;
extern s32 D_80106610;
extern s32 D_80106620[];
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif
extern s32 D_801066DC;
extern s32 D_80125820;
extern s32 D_80133B80;
extern s32 D_80133B88;
extern s32 D_80133B8C;
extern s32 D_80133B90;
extern s32 D_80133B94;
extern s32 D_80133B9C;
extern u32 D_80133C2C;
extern s32 D_80133C30;

#ifdef TARGET_PC
/* PC: D_801056E0's first s32 (above). */
#define SETALL(v) D_801056E0[0] = D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = (v)
#else
#define SETALL(v) D_801056E0 = D_801064B0[0] = D_801064B0[1] = D_801064B0[2] = D_801064B0[3] = (v)
#endif

/* func_8010B778_ovl2 - name: runMatchScreen(screen)
 *
 * One frame of screens 1 to 0x28 (func_80106944_ovl2 calls it for them): counts the frames, picks the music
 * (func_8010B5BC_ovl2) and runs the screen by its number, ending it by setting D_800457A0.
 */
void func_8010B778_ovl2(s32 arg0) {
    s32 n;
    s32 r;

    if (D_8009ED18 >= 0x7FFF) {
        D_8009ED18 = 0x7FFF;
    }
    func_800DD668_ovl1(D_8009ED18, 0x190, 0x28);
    D_80133B80 = -1;
    func_8010B6A4_ovl2();
    func_8010B5BC_ovl2();
    func_8010B6F0_ovl2();
    switch (arg0) {
    case 0x1:
        D_801056D0 = -0xFF;
        D_80047EB0 = 0;
        func_8001B3E4(D_800BD5A0 + 0xA);
        func_8010A860_ovl2();
        break;
    case 0x2:
    case 0x8:
    case 0xE:
    case 0x14:
        func_8010C998_ovl2(-1);
        D_801056D0 = 0;
        SETALL(-4);
        func_8011E304_ovl2(0, 0, 0, 0xFF);
        func_80108E28_ovl2(0xF8);
        if (D_8009ED18 >= 0xA6) {
            func_8010A7CC_ovl2(1);
            D_800A9418 = 0;
            D_800A10D4 = 0;
            D_8009ED18 = 0;
            D_800A93C4 = 0;
        }
        break;
    case 0x3:
    case 0x9:
    case 0xF:
    case 0x15:
        D_80106260 = 0;
        if (!(D_800A10D4 & 1)) {
            switch (D_80133C2C & 0x70) {
            case 0x10:
                func_8011E304_ovl2(0x80, 0x80, 0x80, 0x40);
                switch (D_8009ED18) {
                case 0x5A:
                    func_8011DC30_ovl2(0);
                    break;
                case 0x6E:
                    func_8011E3AC_ovl2(-1, 0);
                    break;
                }
                break;
            case 0x20:
                func_8011E304_ovl2(0x80, 0x80, 0x80, 0x40);
                switch (D_8009ED18) {
                case 0x13B:
                    func_8011DC30_ovl2(1);
                    break;
                case 0x14A:
                    func_8011E3AC_ovl2(-1, 0);
                    break;
                default:
                    if (D_8009ED18 < 0x12C && D_8009ED18 % 28 == 0xF) {
                        func_8011DC30_ovl2(0);
                    }
                    break;
                }
                break;
            case 0x30:
                func_8011E304_ovl2(0x80, 0x80, 0x80, 0x40);
                switch (D_8009ED18) {
                case 0x5A:
                    func_8011DC30_ovl2(0);
                    break;
                case 0x6E:
                    func_8011DC30_ovl2(1);
                    break;
                case 0x82:
                    func_8011DC30_ovl2(2);
                    break;
                }
                break;
            case 0x40:
                func_8011E304_ovl2(0x20, 0x20, 0x20, 0x40);
                if (D_8009ED18 == 0x96) {
                    func_8011DC30_ovl2(0);
                }
                break;
            case 0x50:
                func_8011E304_ovl2(0x80, 0x80, 0x80, 0x40);
                if (D_8009ED18 == 0xB4) {
                    func_8011DC30_ovl2(0);
                }
                break;
            case 0x60:
                func_8011E304_ovl2(0x80, 0x80, 0x80, 0x40);
                if (D_8009ED18 == 0x12C) {
                    func_8011DC30_ovl2(0);
                }
                break;
            }
            SETALL(-10);
            func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
            func_80108910_ovl2();
            if (D_800A10D4 != 0) {
                if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
                    D_8009ED18 = 0x100;
                    D_800A10D4 |= 1;
                }
            } else if (func_800E87E0_ovl1(0, 8) == 0) {
                if (D_8009ED18 >= D_80133C30 || func_800E8A14_ovl1(0) != 0) {
                    if (D_8010663E & 0x1000) {
                        D_800A10D4 = 0x80;
                    } else if (D_8010663E & 0xC000) {
                        D_800A10D4 = 0x40;
                    } else {
                        D_800A10D4 = 1;
                        D_8009ED18 = 0x100;
                    }
                }
            }
        } else {
            func_8010A7CC_ovl2(5);
        }
        func_800DD668_ovl1(D_80133B88 / 3600, 0x20, 0x28);
        func_800DD668_ovl1(D_80133B88 / 60 % 60, 0x36, 0x28);
        break;
    case 0x4:
    case 0xA:
    case 0x10:
    case 0x16:
        func_8010C998_ovl2(-1);
        D_801056D0 = 0;
        SETALL(-4);
        func_8011E304_ovl2(0, 0, 0, 0xFF);
        func_80108E28_ovl2(0xF8);
        if (D_8009ED18 >= 0xD2) {
            func_8010A7CC_ovl2(4);
            D_800A9418 = 0;
            D_800A10D4 = 0;
            D_8009ED18 = 0;
            D_800A93C4 = 0;
        }
        break;
    case 0x5:
    case 0xB:
    case 0x11:
    case 0x17:
        func_80109418_ovl2();
        D_80106260 = D_80133B94 << 8;
        if (!(D_800A10D4 & 1)) {
            SETALL(-4);
            func_80108910_ovl2();
            func_80108E28_ovl2(0xF8);
            func_80109174_ovl2();
            if (D_800A10D4 != 0) {
                if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
                    D_8009ED18 = 0;
                    D_800A10D4 |= 1;
                }
            } else {
                n = 0x150;
                if (D_80106464 & 0x1000) {
                    n = 0x1B0;
                }
                if (func_800E87E0_ovl1(0, 8) == 0) {
                    if (D_8009ED18 >= n || func_800E8A14_ovl1(0) != 0) {
                        if (D_8010663E & 0x1000) {
                            D_800A10D4 = 0x80;
                        } else if (D_8010663E & 0xC000) {
                            D_800A10D4 = 0x40;
                        } else {
                            D_800A10D4 = 2;
                        }
                    }
                }
            }
        } else {
            func_8010A7CC_ovl2(3);
        }
        func_800DD668_ovl1(D_80133B88 / 3600, 0x20, 0x28);
        func_800DD668_ovl1(D_80133B88 / 60 % 60, 0x36, 0x28);
        break;
    case 0x6:
    case 0xC:
    case 0x12:
    case 0x18:
        D_80106260 = 0;
        func_80109418_ovl2();
        if (!(D_800A10D4 & 1)) {
            SETALL(-10);
            func_80108910_ovl2();
            func_80108E28_ovl2(0xF8);
            func_8010A948_ovl2();
            if (D_800A10D4 != 0) {
                if (func_800E87E0_ovl1(0xFF, 0x10) == 0) {
                    D_8009ED18 = 0;
                    D_800A10D4 |= 1;
                }
            } else if (func_800E87E0_ovl1(0, 8) == 0) {
                if (D_80106620[0] >= 0xF || func_800E8A14_ovl1(0) != 0) {
                    if (D_8010663E & 0x1000) {
                        D_800A10D4 = 0x80;
                    } else if (D_8010663E & 0xC000) {
                        D_800A10D4 = 0x40;
                    } else {
                        D_800A10D4 = 0x10;
                    }
                }
            }
        } else {
            func_8010A7CC_ovl2(2);
        }
        func_800DD668_ovl1(D_80133B88 / 3600, 0x20, 0x28);
        func_800DD668_ovl1(D_80133B88 / 60 % 60, 0x36, 0x28);
        break;
    case 0x7:
    case 0xD:
    case 0x13:
    case 0x19:
        if (!(D_800A10D4 & 1)) {
            func_80108910_ovl2();
            func_800E61FC_ovl1(-1, 0, 0x3E8, 0, 0xFF, 0x80);
            SETALL(-5);
            func_80109DA8_ovl2();
            if (D_800A10D4 != 0) {
                if (func_800E87E0_ovl1(0xFF, 0xA) == 0) {
                    D_8009ED18 = 0;
                    D_800A10D4 |= 1;
                }
            } else if (func_800E87E0_ovl1(0, 8) == 0) {
                if (D_8009ED18 >= 0x100 || func_800E8A14_ovl1(0) != 0) {
                    if (D_8010663E & 0x1000) {
                        D_800A10D4 = 0x80;
                    } else {
                        D_800A10D4 = 0x40;
                    }
                }
            }
        } else {
            func_8010A7CC_ovl2(1);
        }
        break;
    case 0x1A:
        D_8009ED1C = 2;
        SETALL(-0xB);
        func_80108FF4_ovl2(-1);
        if (D_800A957C & 1) {
            D_801066DC = 2;
        } else if (D_800A957C & 0xC) {
            D_801066DC = 3;
        } else {
            D_801066DC = 4;
        }
        D_80106518 = 0;
        func_8011B674_ovl2();
        func_8001E7A4(1);
        func_80018210(3);
        func_80018240();
        func_800E1FE0_ovl1(0, 0x17);
        D_80106138 = 0;
        D_8009ED18 = 0;
        D_800A10D4 = 0;
        D_800A872C++;
        break;
    case 0x1B:
        SETALL(-0xB);
        func_80108FF4_ovl2(0);
        func_800E87E0_ovl1(0, 8);
        if (func_8010AD7C_ovl2() == 0) {
            D_8009ED18 = 0;
            D_800A10D4 = 0;
            D_80133B94 = 0;
            D_800A872C++;
            func_8010AE7C_ovl2(0);
        } else if (func_800E8A14_ovl1(0) != 0) {
            D_800A872C = 0x1D;
        }
        break;
    case 0x1C:
        SETALL(-0xB);
        func_80108910_ovl2();
        func_80108FF4_ovl2(0);
        if (D_800A10D4 & 0xF0) {
            if (func_80018220(-1) < 0) {
                D_800A872C = 0x1D;
            }
        } else {
            func_801089E8_ovl2(D_80133B94);
            switch (D_80106620[D_80133B94]) {
            case -2:
                D_80106620[D_80133B94]++;
                func_8010AD20_ovl2(D_80133B94);
                break;
            case -1:
                if (func_80018220(-1) < 0) {
                    D_80106620[D_80133B94]++;
                    func_8010AC9C_ovl2(D_80133B94);
                }
                break;
            case 1:
                if (D_8009ED18 == 0x3C) {
                    D_80106620[D_80133B94] = 3;
                }
                break;
            case 3:
                if (D_8009ED18 == 0x64) {
                    D_80106620[D_80133B94] = 4;
                }
            case 4:
            case 5:
            case 6:
#ifdef TARGET_PC
                /* PC: the record's address goes to func_800DD5A4_ovl1 as the key of a text (MenuKey, port_decls.h);
                 * the N64 passes the address itself. */
                {
                    MenuKey name = menu_key_text(func_801089B4_ovl2(D_80133B94));
                    func_800DD5A4_ovl1(name, 0xF0, 0xB4, 0x8030, 0x800);
                }
#else
                func_800DD5A4_ovl1(func_801089B4_ovl2(D_80133B94), 0xF0, 0xB4, 0x8030, 0x800);
#endif
                break;
            case 7:
#ifdef TARGET_PC
                /* PC: the record's address as a text's key, as above. */
                {
                    MenuKey name = menu_key_text(func_801089B4_ovl2(D_80133B94));
                    func_800DD5A4_ovl1(name, 0xF0, 0xB4, 0x8030, 0x800);
                }
#else
                func_800DD5A4_ovl1(func_801089B4_ovl2(D_80133B94), 0xF0, 0xB4, 0x8030, 0x800);
#endif
                if (func_80018220(-1) < 0) {
                    D_8009ED18 = 0;
                    D_80106620[D_80133B94] = 8;
                }
                break;
            case 8:
                if (D_8009ED18 == 0x1E) {
                    D_80106620[D_80133B94] = 9;
                }
                break;
            case 0:
            case 2:
                break;
            }
            if (func_800E8A14_ovl1(0) != 0) {
                D_800A872C = 0x1D;
            } else if (D_80106620[D_80133B94] >= 9) {
                D_8009ED18 = 0;
                D_80106620[D_80133B94] = -2;
                D_800A10D4++;
                if (D_800A10D4 >= D_801066DC) {
                    D_800A10D4 = 0x10;
                    func_80108954_ovl2();
                    D_80106138 = 0;
                    func_800E1FE0_ovl1(0, 0x22);
                } else {
                    D_80133B94 = D_800A10D4;
                    func_8010AE7C_ovl2(D_800A10D4);
                }
            }
        }
        break;
    case 0x1D:
        SETALL(-0xB);
        func_80108FF4_ovl2(0);
        func_80108910_ovl2();
        if (func_800E87E0_ovl1(0xFF, 4) == 0) {
            D_800A872C = 0x1E;
        }
        break;
    case 0x1E:
        func_80018218();
        func_80018248();
        D_801056D0 = 0xFF;
        func_800176E8(0);
        if (D_80125820 >= 0) {
            func_80017444(D_80125820);
            D_80125820 = -1;
        }
        D_800A872C = 0;
        D_800457A0 = -2;
        break;
    case 0x1F:
        D_80047EB0 = 0;
        D_80106518 = 0;
        func_8001B3E4(D_800BD5A0);
        func_8001E7A4(1);
        D_8009ED1C = 2;
        D_80133B94 = func_80109AB8_ovl2();
        func_80109CDC_ovl2();
        if (D_80133B94 >= 0) {
            D_800A872C = 0x20;
            D_800A10D4 = 0;
            D_800A93C4 = 0;
            D_8009ED18 = 0;
        } else {
            D_800A872C = 0;
        }
        break;
    case 0x21:
        if (!(D_800A10D4 & 1)) {
            func_80108910_ovl2();
            SETALL(-8);
            func_80109DA8_ovl2();
            if (D_800A10D4 != 0) {
                if (func_800E87E0_ovl1(0xFF, 0xA) == 0) {
                    D_8009ED18 = 0;
                    D_800A10D4 |= 1;
                }
            } else if (func_800E87E0_ovl1(0, 8) == 0) {
                if (D_8009ED18 >= 0x100 || func_800E8A14_ovl1(0) != 0) {
                    if (D_8010663E & 0x1000) {
                        D_800A10D4 = 0x80;
                    } else {
                        D_800A10D4 = 0x40;
                    }
                }
            }
        } else if ((D_800A957C & 2) && D_800A93C4 == 0) {
            D_800A93C4 = 1;
            D_800A872C = 0x20;
            D_80133B94++;
        } else {
            D_800A872C = 0;
        }
        break;
    case 0x23:
        D_801056CC = 0xFF;
        D_80047EB0 = 0;
        SETALL(-1);
        D_8009ED1C = 2;
        D_80106138 = 0;
        D_80105814 = -1;
        D_80133B9C = 0;
        D_800A872C = 0x24;
        D_8009ED18 = 0;
        func_8010AEE4_ovl2();
        D_80106138 = 0;
        D_80106260 = 0;
        D_801056EC = -1;
        D_80133B90 = 0;
        D_80133B8C = 0;
        func_80018210(1);
        D_8009EDD4 = 1;
        D_801056D0 = -0xFF;
        D_80104D24 = 0;
        break;
    case 0x24:
        SETALL(-1);
        func_8010B298_ovl2();
        if (D_8009ED18 >= 0x3800 && D_8009ED18 < 0x4000) {
            D_8009ED18 = 0x3000;
        }
        if (D_8009ED18 >= 0x4000) {
            D_8009ED18 = 0x4000;
            r = func_8010B454_ovl2();
            if (r != 0) {
                D_80105814 = -1;
                SETALL(-1);
                func_800E1FE0_ovl1(1, 1);
                func_8001E7A4(0);
                D_80106518 = -1;
                func_800176E8(0);
                func_80018218();
                D_800A872C = r;
                D_8009ED18 = 0;
            }
        } else if (func_800E87E0_ovl1(D_80104D24, 0x10) == 0 && D_80106610 == 0 && func_800E8A14_ovl1(0) != 0) {
            D_8009ED18 = 0x4000;
        }
        break;
    case 0x28:
        D_800A872C = 0;
        D_800457A0 = -1;
        break;
    case 0x6F:
        if (func_800E87E0_ovl1(0, 8) == 0) {
            D_800A872C = 0;
        }
        break;
    case 0x20:
        D_800A872C = 0;
        break;
    case 0x75:
        if (D_801056D0 >= 0) {
            D_80104D24 = 0xFF;
        } else {
            D_80104D24 = -0xFF;
        }
        if (func_800E87E0_ovl1(D_80104D24, 8) == 0) {
            D_8009ED18 = 0;
            D_800A872C++;
        }
        break;
    default:
        D_800457A0 = -1;
        D_800457A6 = 2;
        D_800A872C = 0;
        D_801056D0 = 0xFF;
        break;
    case 0x22:
        break;
    }
    if (D_80133B80 >= 0) {
        func_800173C0(D_80133B80);
    }
}
