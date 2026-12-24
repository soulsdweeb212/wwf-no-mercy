#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif
#ifdef TARGET_PC
/* PC: D_801595B2 is +0xA of menu screen 15 of D_80158360 (port_decls.h's MenuScreen), the one variable there, as
 * overlay 1's func_800EA774_ovl1 reaches it too. */
#define D_801595B2 (D_80158360[15].unkA)
#endif

#ifndef TARGET_PC /* on PC, port.h defines Gfx, a 16-byte command */
typedef struct {
    u32 w0, w1;
} Gfx;
#endif

#define GW(pkt, a, b) { Gfx *_g = (Gfx *)(pkt); _g->w0 = (u32)(a); _g->w1 = (u32)(b); }

typedef struct {
    u8 pad0[0x1290];
    s8 unk1290;
} S800A4480;

typedef struct {
    u8 pad0[0x1E];
    u8 unk1E;
    u8 pad1F[3];
} Team;

typedef struct {
    u8 pad0[0xD8];
    Team unkD8[15];
} S800BD4D0;

extern s8 D_800A3E31;
#ifdef TARGET_PC
/* PC: overlay 3 reads only +0x1290 of D_800A4480 and the teams at +0xD8 of D_800BD4D0, which are variables of their
 * own, D_800A5710 and D_800BD5A8 (as func_801392F0_ovl3 and func_800E430C_ovl1 name them). */
extern s8 D_800A5710;
extern Team D_800BD5A8[];
/* port_decls.h declares these lists by their addresses in memory (D_800F3748, D_8014A360, ...). */
#else
extern S800A4480 D_800A4480;
extern S800BD4D0 D_800BD4D0;
extern u16 D_801595B2;
extern Gfx D_F3748[];
extern Gfx D_F3780[];
extern Gfx D_149FD8[];
extern Gfx D_14A010[];
extern Gfx D_14A048[];
extern Gfx D_14A080[];
extern Gfx D_14A110[];
extern Gfx D_14A148[];
extern Gfx D_14A180[];
extern Gfx D_14A1B8[];
extern Gfx D_14A360[];
#endif
void func_80118424_ovl3(Gfx **, s32);
void func_8011846C_ovl3(Gfx **, s32);
void func_80118E4C_ovl3(Gfx **, s32);
void func_801189A8_ovl3(Gfx **, s32);

/* func_80119F1C_ovl3 - name: drawScreenFrame(gfx, kind, screen)
 *
 * Draws the frame of a menu screen of one of six kinds (inferred): the background lists (D_F3780, then D_14A360 for
 * kind 2 or D_F3748), a dark band (D_149FD8, D_14A010 or D_14A080), the kind's own list (D_14A048, D_14A110,
 * D_14A1B8, D_14A148 or D_14A180 for kinds 0 to 4) and the kind's quadrangles (func_80118424_ovl3), unless
 * D_800A3E31 is set or the kind is 5. Then, by kind: the banner (func_8011846C_ovl3, kind 2), the tabs
 * (func_80118E4C_ovl3, kind 1) or the five choices (func_801189A8_ovl3, kind 5, with screen - 2 as the choice).
 *
 * Worth knowing:
 *   - The lists are in overlay 3's data and named by their physical addresses (D_14A360 is the list at 0x8014A360).
 */
#ifdef TARGET_PC
/* PC: every list's address goes into its command through port.h's port_dl_write_addr; the N64 writes the lists'
 * physical addresses (D_F3748, D_14A360, ...). */
void func_80119F1C_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g;

    g = *arg0;
    port_dl_write_addr(g++, 0xDE000000, D_800F3780); /* DL: call overlay 1's list D_800F3780 */
    if (D_800A3E31 == 0 && arg1 != 5) {
        if (arg1 == 2) {
            port_dl_write_addr(g++, 0xDE000000, D_8014A360); /* DL: call the list D_8014A360 */
        } else {
            port_dl_write_addr(g++, 0xDE000000, D_800F3748); /* DL: call overlay 1's list D_800F3748 */
        }
        GW(g++, 0xFB000000, 0xFFFFFF00);
        GW(g++, 0xE200001C, 0x504240);
        if (arg1 == 4 && D_800BD5A8[D_800A5710].unk1E != 0) {
            GW(g++, 0xFA000000, 0x20);
            port_dl_write_addr(g++, 0xDE000000, D_8014A010); /* DL: call the list D_8014A010 */
        } else {
            GW(g++, 0xFA000000, 0x20);
            if (arg1 == 2) {
                port_dl_write_addr(g++, 0xDE000000, D_8014A080); /* DL: call the list D_8014A080 */
            } else {
                port_dl_write_addr(g++, 0xDE000000, D_80149FD8); /* DL: call the list D_80149FD8 */
            }
        }
        switch (arg1) {
        case 0:
            port_dl_write_addr(g++, 0xDE000000, D_8014A048); /* DL: call the list D_8014A048 */
            break;
        case 1:
            port_dl_write_addr(g++, 0xDE000000, D_8014A110); /* DL: call the list D_8014A110 */
            break;
        case 2:
            port_dl_write_addr(g++, 0xDE000000, D_8014A1B8); /* DL: call the list D_8014A1B8 */
            break;
        case 3:
            port_dl_write_addr(g++, 0xDE000000, D_8014A148); /* DL: call the list D_8014A148 */
            break;
        case 4:
            port_dl_write_addr(g++, 0xDE000000, D_8014A180); /* DL: call the list D_8014A180 */
            break;
        }
        if (arg1 != 5) {
            func_80118424_ovl3(&g, arg1);
        }
    }
    switch (arg1) {
    case 2:
        if (D_800A3E31 == 0 && (arg2 != 0xF || D_801595B2 == 0)) {
            func_8011846C_ovl3(&g, arg2);
        }
        break;
    case 1:
        func_80118E4C_ovl3(&g, arg2);
        break;
    case 5:
        if (arg2 < 0 || D_800A3E31 != 0) {
            func_801189A8_ovl3(&g, -1);
        } else {
            func_801189A8_ovl3(&g, arg2 - 2);
        }
        break;
    }
    *arg0 = g;
}
#else
void func_80119F1C_ovl3(Gfx **arg0, s32 arg1, s32 arg2) {
    Gfx *g;

    g = *arg0;
    GW(g++, 0xDE000000, D_F3780);
    if (D_800A3E31 == 0 && arg1 != 5) {
        if (arg1 == 2) {
            GW(g++, 0xDE000000, D_14A360);
        } else {
            GW(g++, 0xDE000000, D_F3748);
        }
        GW(g++, 0xFB000000, 0xFFFFFF00);
        GW(g++, 0xE200001C, 0x504240);
        if (arg1 == 4 && D_800BD4D0.unkD8[D_800A4480.unk1290].unk1E != 0) {
            GW(g++, 0xFA000000, 0x20);
            GW(g++, 0xDE000000, D_14A010);
        } else {
            GW(g++, 0xFA000000, 0x20);
            if (arg1 == 2) {
                GW(g++, 0xDE000000, D_14A080);
            } else {
                GW(g++, 0xDE000000, D_149FD8);
            }
        }
        switch (arg1) {
        case 0:
            GW(g++, 0xDE000000, D_14A048);
            break;
        case 1:
            GW(g++, 0xDE000000, D_14A110);
            break;
        case 2:
            GW(g++, 0xDE000000, D_14A1B8);
            break;
        case 3:
            GW(g++, 0xDE000000, D_14A148);
            break;
        case 4:
            GW(g++, 0xDE000000, D_14A180);
            break;
        }
        if (arg1 != 5) {
            func_80118424_ovl3(&g, arg1);
        }
    }
    switch (arg1) {
    case 2:
        if (D_800A3E31 == 0 && (arg2 != 0xF || D_801595B2 == 0)) {
            func_8011846C_ovl3(&g, arg2);
        }
        break;
    case 1:
        func_80118E4C_ovl3(&g, arg2);
        break;
    case 5:
        if (arg2 < 0 || D_800A3E31 != 0) {
            func_801189A8_ovl3(&g, -1);
        } else {
            func_801189A8_ovl3(&g, arg2 - 2);
        }
        break;
    }
    *arg0 = g;
}
#endif
