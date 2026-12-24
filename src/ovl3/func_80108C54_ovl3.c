#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0;
    u32 w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    Vec3 pos;
    Vec3 rot;
    f32 scale;
} Place;

#ifdef TARGET_PC
/* PC: the screens, their definitions and their entries are port_decls.h's MenuScreen, MenuScreenDef and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreenDef Def;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x88];
} Part;

typedef struct {
    s32 unk0;
    u8 unk4;
} Def;

typedef struct {
    Def *unk0;
    s16 unk4;
    u8 pad6[0xE];
    Part *unk14;
    u8 pad18[0x44];
    void *unk5C;
    u8 pad60[0xD8];
} Menu;
#endif

typedef struct {
    u8 pad0[4];
    s8 unk4;
    s8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0x23C];
    s32 unk23C;
} S800A84F0;

#ifndef TARGET_PC /* on PC, port_decls.h declares D_80158360 */
extern Menu D_80158360[];
#endif
extern S800A945C D_800A945C;
extern s8 D_800A3E31; /* D_800A1974 + 0x24BD */
extern s32 D_800BD950; /* D_800BD94C + 4 */
#ifdef TARGET_PC /* PC: the s32 at D_800A84F0 + 0x23C is the variable D_800A872C (as func_800E91A0_ovl1) */
extern s32 D_800A872C;
#else
extern S800A84F0 D_800A84F0;
#endif
/* pairs, read as [n * 2] and [n * 2 + 1] */
extern s16 D_80147F10[];
extern s16 D_80147EE0[];
extern s16 D_80147EFC[];
extern s32 D_80147F2C;
extern s32 D_800457A0;
extern s16 D_800457A4;
extern s16 D_80155620;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_8015562C, the display lists */
extern u8 *D_8015562C;
#endif
extern Gfx *D_80155630;
extern s32 D_80155634;
#ifndef TARGET_PC /* on PC, port_decls.h declares D_80155638, the vertex blocks */
extern u8 *D_80155638;
#endif
extern f32 D_80155640;
extern Part *D_801581A8;
extern u8 D_801581C2;
extern u8 D_80158200;
extern u8 *D_80158328;
extern s32 D_801056D0;
extern s32 D_80097EC0;
extern s32 D_800A10B0;
extern s8 D_800F2970;

void func_8012D2EC_ovl3(s32);
void func_80146610_ovl3(s16);
void func_800E1FE0_ovl1(s32, s32);
void func_801463F0_ovl3(void);
s32 func_800E1DA8_ovl1(s32, s32);
s32 func_80111158_ovl3(void);
s32 func_801089B0_ovl3(Menu *, s32, s32);
s32 func_80108BF8_ovl3(s32, Part *, Menu *, s32);
void func_801079B4_ovl3(Part *, s32, Place *, f32, Menu *, s32);
void func_80107498_ovl3(Part *, Place *, s32, s32, s32);
void func_80117A84_ovl3(Gfx **, s32);
void func_8011A81C_ovl3(Gfx **, s32);
void func_80146574_ovl3(void);
void func_800DF694_ovl1(void);

/* func_80108C54_ovl3 - name: menusFrame()
 *
 * One frame of the menus. Steps the pulse D_80158200 (and its brightness D_801581C2), switches to the other of the
 * two display lists and vertex blocks (D_80155634) and writes 0xDF000000 (G_ENDDL) as the list's first command. Then
 * runs either a pending change of the background music and screen (D_800A3E31: func_800E1FE0_ovl1 with the pairs of
 * D_80147F10, D_80147EE0 or D_80147EFC, while D_800457A4 is the waiting screen 0x29) or the menus' input
 * (func_80111158_ovl3). Draws every screen that is chosen or still visible (func_801089B0_ovl3), entry by entry
 * (func_80108BF8_ovl3, func_801079B4_ovl3, func_80107498_ovl3), fades the backdrop's D_801056D0 towards 0, and draws
 * the overlays of the list (func_80117A84_ovl3, func_8011A81C_ovl3). Returns -1 when D_800457A0 asks to leave the
 * menus (it then sets the next part of the game, D_800A10B0, by D_800457A0's value), else 0 after ageing overlay 1's
 * cache (func_800DF694_ovl1).
 *
 * Terms:
 *   screen  one of the menus' 0x2B screens, each with a 0x138-byte menu record in D_80158360; D_800457A4 is the one
 *           shown.
 *
 * Worth knowing:
 *   - Screens 0x26 and 0x27 are always drawn with flag 0x10.
 *   - D_800A3E31 negative means a change by the pairs of D_80147F10 (index ~D_800A3E31).
 *   - What D_800A10B0's values (1, 2, 3, 6, 0x12, 0x18, 0x22, 0x40) start is inferred to be the next part of the game
 *     (a match, create-a-wrestler, ...).
 */
s32 func_80108C54_ovl3(void) {
    Place place;
    s32 i;
    s32 j;
    s32 f;
    s32 flags;
    Menu *m;
    Part *p;

    if (D_80158200 & 0x80) {
        D_80158200 -= 0x10;
    } else {
        D_80158200 -= 4;
    }
    if (D_80158200 & 0x80) {
        D_801581C2 = (0xFF - D_80158200) * 2;
    } else {
        D_801581C2 = D_80158200 * 2;
    }
    D_80155634 ^= 1;
#ifdef TARGET_PC
    /* PC: the two lists hold MENU_DL_COMMANDS commands each (0x9000 bytes on the N64, 16-byte commands here). */
    D_80155630 = D_8015562C + D_80155634 * MENU_DL_COMMANDS;
#else
    D_80155630 = (Gfx *)(D_8015562C + D_80155634 * 0x9000);
#endif
    D_80158328 = D_80155638 + D_80155634 * 0x5000;
    GW(D_80155630++, 0xDF000000, 0);
    if (D_80147F2C != 0) {
        if (D_800457A4 == 1) {
            S800A945C *q = &D_800A945C;

            D_800457A4 = q->unk4;
            func_8012D2EC_ovl3(q->unk4);
            D_800A3E31 = 1;
            D_80147F2C = 0;
            q->unk5 = q->unk4 + 4;
            if (D_800F2970 != 0) {
                func_80146610_ovl3(1);
            }
        } else if (D_800457A4 >= 2) {
            D_80147F2C = 0;
        }
    }
    if (D_800A3E31 != 0) {
        D_800BD950++;
        if (D_800A3E31 < 0) {
            s32 n = ~D_800A3E31;

            func_800E1FE0_ovl1(D_80147F10[n * 2], D_80147F10[n * 2 + 1]);
            D_800A3E31 = 0;
            D_800BD950 = 0;
        } else {
            func_801463F0_ovl3();
            if (D_800A3E31 == 1) {
                if (D_800A945C.unk5 >= 0) {
                    func_800E1FE0_ovl1(D_80147EE0[D_800A945C.unk5 * 2], D_80147EE0[D_800A945C.unk5 * 2 + 1]);
                } else {
                    func_800E1FE0_ovl1(D_80147EFC[D_800A945C.unk4 * 2], D_80147EFC[D_800A945C.unk4 * 2 + 1]);
                }
                D_80155620 = D_800457A4;
                D_800457A4 = 0x29;
                D_800A3E31++;
            } else if (func_800E1DA8_ovl1(-1, -1) == 0) {
                D_800A3E31 = 0;
                D_800BD950 = 0;
                D_800457A4 = D_80155620;
            }
        }
    } else {
        func_80111158_ovl3();
    }
    m = &D_80158360[D_800457A4];
    D_801581A8 = &m->unk14[m->unk4];
    for (i = 0, m = D_80158360; i < 0x2B; i++, m++) {
        flags = (i == D_800457A4);
        if (i == 0x26 || i == 0x27) {
            flags |= 0x10;
        }
        if (func_801089B0_ovl3(m, flags, i) != 0 || flags != 0) {
            p = m->unk14;
            for (j = 0; j < m->unk0->unk4; j++, p++) {
                f = func_80108BF8_ovl3(j, p, m, flags);
                func_801079B4_ovl3(p, f, &place, D_80155640, m, j + i * 2);
                func_80107498_ovl3(p, &place, f, j, i);
            }
        } else {
#ifdef TARGET_PC /* PC: +0x5C is the first child of the screen's node (SceneNode's child) */
            m->unk58.child = NULL;
#else
            m->unk5C = NULL;
#endif
        }
    }
#ifdef TARGET_PC /* PC: D_800A872C, as above */
    if (D_800457A0 == 0 && D_800A872C == 0) {
#else
    if (D_800457A0 == 0 && D_800A84F0.unk23C == 0) {
#endif
        if (D_801056D0 > 0) {
            D_801056D0 -= 0x20;
            if (D_801056D0 < 0) {
                D_801056D0 = 0;
            }
        } else {
            D_801056D0 += 0x10;
            if (D_801056D0 > 0) {
                D_801056D0 = 0;
            }
        }
    }
    func_80117A84_ovl3(&D_80155630, D_801056D0);
    func_8011A81C_ovl3(&D_80155630, D_800457A4);
    if (D_800457A0 != 0) {
        switch (D_800457A0) {
        case -1:
            D_800A10B0 = 3;
            break;
        case -3:
            D_800A10B0 = 6;
            break;
        case -8:
        case -4:
            D_800A10B0 = 0x22;
            break;
        case -5:
            D_800A10B0 = 1;
            D_80097EC0 |= 0x8000000;
            break;
        case -6:
            D_800A10B0 = 1;
            D_80097EC0 |= 0x2000000;
            break;
        case -7:
            D_800A10B0 = 0x40;
            break;
        case -9:
            D_800A10B0 = 0x18;
            break;
        case -10:
            D_800A10B0 = 2;
            break;
        default:
            D_800A10B0 = 0x12;
            break;
        }
        if (D_800F2970 != 0) {
            func_80146574_ovl3();
            func_80146610_ovl3(0);
            D_800F2970 = 0;
        }
        return -1;
    }
    func_800DF694_ovl1();
    return 0;
}
