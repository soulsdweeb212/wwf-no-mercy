#include "common.h"

typedef struct {
    u32 w0;
    u32 w1;
} Gfx;

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[5];
    u8 unk5;
} S800A945C;

typedef struct {
    u8 pad0[0xD0];
    u8 unkD0;
} S800BD4D0;

extern S800A945C D_800A945C;
extern S800BD4D0 D_800BD4D0;
extern s16 D_800457A4;
extern u16 D_801595B2;
extern s8 D_801581E8;
extern Gfx *D_80105830;
extern u8 D_8010583C[];
extern Gfx *D_80105A48;
extern u8 D_80105A54[];
extern u8 D_800F3840[];
extern u8 D_F36C8[];
void func_800E20C4_ovl1(u8 *);
s32 func_801091F0_ovl3(void);
s32 func_8010B63C_ovl3(s32);
void func_80114798_ovl3(Gfx **);
void func_80117CCC_ovl3(Gfx **, s32, s32, s32);
void func_801196E8_ovl3(Gfx **);
void func_80119F1C_ovl3(Gfx **, s32, s32);
void func_8011A250_ovl3(Gfx **);

/* func_8011A81C_ovl3 - name: drawMenuScreen(gfx, screen)
 *
 * Builds the menus' two display lists for a frame: the first (its start kept in D_80105830, camera D_8010583C) draws
 * the screen's frame and contents by `screen` (func_80119F1C_ovl3 with kinds 0 to 5, func_80114798_ovl3,
 * func_801196E8_ovl3, func_8011A250_ovl3) and ends with D_800F3840; the second (D_80105A48, camera D_80105A54) draws
 * the overlay picture that D_800457A4 asks for (func_80117CCC_ovl3) and ends the same way.
 *
 * Worth knowing:
 *   - func_80108C54_ovl3 calls it with D_80155630 and D_800457A4.
 *   - Cases 5 to 0x1E fall through into case 0xD.
 */
void func_8011A81C_ovl3(Gfx **arg0, s32 arg1) {
    Gfx *g;

    g = *arg0;
    D_80105830 = g;
    func_800E20C4_ovl1(D_8010583C);
    GW(g++, 0xDE000000, D_F36C8);
    switch (arg1) {
    case 2:
    case 3:
    case 4:
        func_80119F1C_ovl3(&g, 0, arg1);
        func_80119F1C_ovl3(&g, 2, arg1);
        func_80119F1C_ovl3(&g, 5, arg1);
        break;
    case 0x29:
        if (D_800A945C.unk5 < 6) {
            func_80119F1C_ovl3(&g, 5, -1);
        }
        break;
    case 5:
    case 6:
    case 7:
    case 9:
    case 0xC:
    case 0x12:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x1E:
        func_80119F1C_ovl3(&g, 1, arg1);
    case 0xD:
        func_80119F1C_ovl3(&g, 2, arg1);
        break;
    case 0x1A:
    case 0x1B:
        func_80114798_ovl3(&g);
        break;
    case 0xF:
        if (D_801595B2 == 0) {
            func_80119F1C_ovl3(&g, 2, arg1);
            func_80119F1C_ovl3(&g, 3, arg1);
        } else {
            func_80119F1C_ovl3(&g, 4, arg1);
            func_801196E8_ovl3(&g);
        }
        break;
    case 0x18:
        func_80119F1C_ovl3(&g, 2, arg1);
        func_80119F1C_ovl3(&g, 3, arg1);
        func_8011A250_ovl3(&g);
        break;
    }
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    D_80105A48 = g;
    func_800E20C4_ovl1(D_80105A54);
    GW(g++, 0xDE000000, D_F36C8);
    GW(g++, 0xFB000000, 0xFFFFFF00);
    switch (D_800457A4) {
    case 0x2A:
        switch (func_8010B63C_ovl3(0)) {
        case 0x1A:
        case 0x1B:
            func_80117CCC_ovl3(&g, 0xA, 0x3FF, 0);
            break;
        case 0x19:
            func_80117CCC_ovl3(&g, D_800BD4D0.unkD0 + 0xD, 0x3FF, 0);
            break;
        }
        break;
    case 0x1A:
    case 0x1B:
        func_80117CCC_ovl3(&g, 0xA, 0x3FF, 0);
        break;
    case 0x19:
    case 0x1D:
        func_80117CCC_ovl3(&g, D_800BD4D0.unkD0 + 0xD, 0x3FF, 0);
        break;
    case 0xA:
        func_80117CCC_ovl3(&g, 0xB, 0x3FF, 0);
        break;
    default:
        if (func_801091F0_ovl3() == 2 && D_801581E8 != 0) {
            func_80117CCC_ovl3(&g, 0xC, 0x3FF, 0);
        }
        break;
    }
    GW(g++, 0xE3001201, 0x2000);
    GW(g++, 0xDE000000, D_800F3840);
    GW(g++, 0xDF000000, 0);
    *arg0 = g;
}
