#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0xE];
    u8 unk12;
    u8 pad13[5];
    s32 unk18;
} S80097EC0;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_800173C0 */
void func_800173C0(s32);
#endif
s32 func_80017568(s32);
s32 func_80036110(void);
s32 func_800E1DA8_ovl1(s32, s32);
s32 func_800E87E0_ovl1(s32, s32);
s32 func_800E8A14_ovl1(s32);
void func_800F2860_ovl1(s32);
s32 func_8010B6F0_ovl2(void);
void func_8010C998_ovl2(s32);
void func_8010CE9C_ovl2(s32, s32);
s32 func_8010DEB0_ovl2(s32);
void func_8011DC30_ovl2(s32);
extern S80097EC0 D_80097EC0;
extern s32 D_8009ED18;
extern s32 D_800A9418;
extern s32 D_801056A8[];
extern s32 D_80106450[];
extern s32 D_80106620[];
#ifdef TARGET_PC
/* PC: D_8010663E is a field of overlay 1's controller record D_80106638 (port_decls.h's PadRecord; docs/port.md,
 * "Names inside other objects"). */
#define D_8010663E D_80106638.pressed
#else
extern u16 D_8010663E;
#endif
extern s16 D_80106682;
extern s32 D_80106688[];
extern s16 D_801066D8;
#ifndef TARGET_PC /* on PC, D_8012588E is the field unk2 of the rows of D_8012588C (port_decls.h's WrestlerAction) */
extern u16 D_8012588E[];
#endif
extern s16 D_80133C40;
extern s16 D_80133C42;
extern u16 D_80133C44;
extern s16 D_80133C46;
extern s32 D_80133C74;
extern s32 D_80133C78;
extern s16 D_80133C88;
extern s16 D_80133C8A;
extern s16 D_80133C8C;
extern s16 D_8015CCCC[];
extern s16 D_8015CD90[];

/* func_8010DF98_ovl2 - name: runSceneStep(step)
 *
 * One frame of a step of the scripted screens 0x29 to 0x2E (inferred): waits for the wrestlers' moves
 * (func_800E87E0_ovl1, func_800E8A14_ovl1) and plays the sounds of the step (func_800173C0).
 */
s32 func_8010DF98_ovl2(s32 arg0) {
    s32 k = func_800E8A14_ovl1(0);
    s32 n;

    if (D_800A9418 == 1) {
        if (func_800E87E0_ovl1(D_80133C74, D_80133C78) == 0) {
            return -1;
        }
    } else {
        func_800E87E0_ovl1(0, D_80133C78);
        switch (D_80133C44 & 0xF0) {
        case 0x60:
            if (k != 0) {
                D_800A9418 = 1;
            } else if (D_80133C42 < 0) {
                if (func_800E1DA8_ovl1(-1, -1) == 0) {
                    D_800A9418 = 1;
                }
            } else if (D_8009ED18 >= D_80133C42) {
                D_800A9418 = 1;
            }
            break;
        case 0x20:
            n = D_80133C44 & 3;
            if (k != 0) {
                D_800A9418 = 1;
            } else if (D_80133C42 < 0) {
#ifdef TARGET_PC
                /* PC: the N64 steps two u16 a row from D_8012588E, the field +0x02 of row 0 of D_8012588C: the PC reads
                 * that row's unk2. */
                if (D_8012588C[D_8015CCCC[n]].unk2 & 0x800) {
#else
                if (D_8012588E[D_8015CCCC[n] * 2] & 0x800) {
#endif
                    if (D_80106450[n] >= 2) {
                        D_801056A8[n]++;
                        if (D_80106620[n] < D_801056A8[n]) {
                            D_800A9418 = 1;
                        } else {
                            func_8010CE9C_ovl2(n + 4, D_80106688[n] + D_801056A8[n]);
                            D_80106450[n] = 1;
                        }
                    }
                } else if (D_8015CD90[n] <= 0) {
                    D_800A9418 = 1;
                }
            } else if (D_8009ED18 >= D_80133C42) {
                D_800A9418 = 1;
            }
            break;
        case 0x30:
            if (D_800A9418 < 0) {
                D_800A9418--;
                if (D_800A9418 < -8) {
                    D_800A9418 = 1;
                }
            } else if (D_80133C42 < 0) {
                if (D_801066D8 >= 0x400 && D_801066D8 < 0x800 && k != 0) {
                    D_800A9418 = -1;
                    D_801066D8 = 0x800;
                } else if (D_801066D8 < 0x800 && k != 0) {
                    D_801066D8 = 0x400;
                }
            } else if (D_8009ED18 >= D_80133C42) {
                D_800A9418 = -1;
                D_801066D8 = 0x800;
            }
            break;
        case 0x40:
            if (D_800A9418 < 0) {
                func_800E87E0_ovl1(0, 10);
                D_800A9418--;
                if (D_800A9418 < -12) {
                    D_800A9418 = 1;
                } else if (D_800A9418 >= -7) {
                    D_801066D8 += 0x20;
                }
            } else {
                func_800E87E0_ovl1(-0x80, 10);
                n = D_80106682 & 0xF;
                if (D_8010663E & 0x800) {
                    D_801066D8--;
                    if (D_801066D8 < 0) {
                        D_801066D8 = n - 1;
                    }
                    func_800173C0(0x401);
                } else if (D_8010663E & 0x400) {
                    D_801066D8++;
                    if (D_801066D8 >= n) {
                        D_801066D8 = 0;
                    }
                    func_800173C0(0x401);
                } else if (D_8010663E & 0x8000) {
                    D_800A9418 = -1;
                    D_80097EC0.unk12 = D_801066D8;
                    func_800173C0(0x402);
                }
            }
            break;
        case 0x50:
            if (D_80133C42 >= 0) {
                if (D_8009ED18 >= D_80133C42) {
                    D_800A9418 = 1;
                } else {
                    D_800A9418 = 0;
                }
            } else if (k != 0) {
                D_800A9418 = 1;
            }
            break;
        case 0xA0:
            func_800F2860_ovl1(0xB);
            if (D_80097EC0.unk18 != D_801066D8 && k != 0) {
                D_80097EC0.unk18 = D_801066D8;
            } else if ((u32)D_80097EC0.unk18 < (u32)D_801066D8) {
                D_80097EC0.unk18 += 10;
            } else if ((u32)D_801066D8 < (u32)D_80097EC0.unk18) {
                D_80097EC0.unk18 -= 10;
            } else if (k != 0) {
                D_800A9418 = 1;
            }
            break;
        default:
            if (k != 0 || (D_80133C42 >= 0 && D_8009ED18 >= D_80133C42)) {
                D_800A9418 = 1;
            }
            break;
        }
        if (D_80133C8A >= 0) {
            switch (D_80133C8A) {
            case 3:
                func_80017568(0x4F);
                break;
            case 4:
                func_8010C998_ovl2(-1);
                n = func_8010B6F0_ovl2();
                if (D_80133C42 < 0 && n != 0) {
                    D_800A9418 = 1;
                }
                break;
            case 5:
                D_80133C8C++;
                if (D_80133C8C == 0xE6) {
                    func_8011DC30_ovl2(0);
                    D_80133C8A = -1;
                }
                break;
            case 6:
                D_80133C8C++;
                if ((D_80133C8C & 3) == 0 && (func_80036110() & 3) == 0) {
                    func_8011DC30_ovl2(func_80036110() % 32);
                    func_8011DC30_ovl2(func_80036110() % 32);
                }
                break;
            case 9:
                D_80133C8C++;
                if (D_80133C8C == 0x28) {
                    D_80133C88 = 0x3E;
                }
                break;
            }
        }
        if (D_800A9418 == 1) {
            if (arg0 != 0 && k != 0) {
                D_80133C46 = -1;
            }
            if (func_8010DEB0_ovl2(D_80133C40) == 0) {
                return -1;
            }
        }
    }
    return 0;
}
