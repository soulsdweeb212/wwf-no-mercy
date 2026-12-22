#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name this overlay 3 variable D_801595B2_ovl3 (it lies where overlay 2 has memory of its
 * own); overlay 3 uses the same name, so both reach one variable. */
#define D_801595B2 D_801595B2_ovl3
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
extern S800A4480 D_800A4480;
extern S800BD4D0 D_800BD4D0;
extern u16 D_801595B2;
#ifndef TARGET_PC /* on PC, port_decls.h declares these lists by their addresses in memory (D_800F3748, D_8014A360, ...) */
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
        if (arg1 == 4 && D_800BD4D0.unkD8[D_800A4480.unk1290].unk1E != 0) {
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
