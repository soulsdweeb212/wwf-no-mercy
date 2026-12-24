#include "common.h"
#ifdef TARGET_PC
/* PC: overlay 1's files name the menus' screens D_80158360_ovl3 (they lie where overlay 2 has memory of its own);
 * overlay 3 uses the same name, so both reach one variable. */
#define D_80158360 D_80158360_ovl3
#endif

#ifdef TARGET_PC
/* PC: the menus' screens and entries are port_decls.h's MenuScreen and MenuEntry. */
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    u8 pad0[0x4A];
    u16 unk4A;
    u8 pad4C[0x14];
    u16 unk60;
    u16 unk62;
    u8 pad64[0x24];
} Part;

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
    Part *unk14;
    u8 pad18[0x120];
} Menu;
#endif

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4[8];
} Slot;

typedef struct {
    u8 pad0[0x104];
    s32 unk104;
    u8 pad108[2];
    s16 unk10A;
    u8 pad10C[6];
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    u8 pad11A[0xE];
    Slot unk128[50];
} Game;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 padC[0xEC];
    u8 unkF8[4][8];
} S80097EC0;

typedef struct {
    s8 unk0;
    s16 unk2[4];
    u8 unkA[4];
    u8 padE[0x14];
} Team;

typedef struct {
    u8 pad0[0x14];
    s32 unk14;
    u8 pad18[0x18];
    s32 unk30;
} S800A10E4;

#ifdef TARGET_PC
/* PC: the rows are port_decls.h's SaveEntry (D_800A84F8). */
typedef SaveEntry Res;
#else
typedef struct {
    u8 pad0[6];
    s8 unk6;
    s8 unk7;
} Res;
#endif

typedef struct {
    u8 pad0[8];
    Res unk8[1];
} S800A84F0;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} S800AA050;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_801091F0_ovl3 */
s32 func_801091F0_ovl3(void);
#endif
void func_801345FC_ovl3(void);
void func_8013471C_ovl3(s32, s32);
void func_80109238_ovl3(u8 *);
s32 func_8010ABA0_ovl3(void);
void func_801347B0_ovl3(s32, s32, s32);
void func_80134760_ovl3(s32, s32, s32);
#ifdef TARGET_PC
/* PC: D_8015A1D8 is a place inside the screens D_80158360 (port_decls.h). */
#define D_8015A1D8 (D_80158360[25])
#else
extern Menu D_8015A1D8;
#endif
extern Game D_800A9478;
extern S80097EC0 D_80097EC0;
extern s8 D_800BD5A1;    /* D_800BD4D0 + 0xD1 */
extern Team D_800BD5A8[]; /* D_800BD4D0 + 0xD8 */
extern S800A10E4 D_800A10E4;
#ifdef TARGET_PC
/* PC: the rows at +8 of D_800A84F0 are port_decls.h's D_800A84F8, a variable of its own. */
#else
extern S800A84F0 D_800A84F0;
#endif
extern S800AA050 D_800AA050;
extern s32 D_800A4038[];
extern s32 D_800457AC;
extern s32 D_800F2954;

/* func_80135728_ovl3 - name: setupPads(fromMenu)
 *
 * Sets up the four wrestlers of the next match and who controls them (its own comment: "sets up the four pads'
 * wrestlers"), by the game mode: from the menu (func_801345FC_ovl3) when fromMenu, from the slots +0x116 and +0x118 in
 * mode 14, from the run's four wrestlers otherwise; then the count +0x10A, and per mode the rows of D_800BD5A8, the
 * slots of a pairing (func_80134760_ovl3) and the like.
 *
 * Terms:
 *   game mode  func_801091F0_ovl3's answer, the s8 at +0x100 of the match settings D_800A9478.
 *   menu       one of overlay 3's 0x138-byte menu records (in D_80158360 and on, one for each screen): +0x4 the entry
 *              the cursor is on, +0x14 the address of its entries.
 */
void func_80135728_ovl3(s32 arg0) {
    s32 mode;
    s32 n;
    s32 a;
    s32 b;

    mode = func_801091F0_ovl3();
    D_8015A1D8.unkA = 0;
    D_8015A1D8.unk4 = 0;
    if (arg0 != 0) {
        func_801345FC_ovl3();
    } else if (mode == 0xE) {
        func_8013471C_ovl3(D_800A9478.unk116, 0);
        func_8013471C_ovl3(D_800A9478.unk118, 1);
    } else if (mode != 8) {
        func_80109238_ovl3(D_80097EC0.unkF8[0]);
        func_80109238_ovl3(D_80097EC0.unkF8[1]);
        func_80109238_ovl3(D_80097EC0.unkF8[2]);
        func_80109238_ovl3(D_80097EC0.unkF8[3]);
    }
    if (D_800A9478.unk104 & 0x100000) {
        return;
    }
    switch (mode) {
    case 0:
    case 1:
    case 5:
    case 6:
        if (func_8010ABA0_ovl3() == 0) {
            if (D_800A9478.unk104 & 1) {
                D_800A9478.unk10A = 2;
            } else if (D_800A9478.unk104 & 0x202) {
                D_800A9478.unk10A = 4;
            } else {
                D_800A9478.unk10A = 3;
            }
        }
        break;
    case 4:
        if (func_8010ABA0_ovl3() == 0) {
            if (D_800A9478.unk104 & 1) {
                D_800A9478.unk10A = 3;
            } else {
                D_800A9478.unk10A = 4;
            }
        }
        break;
    case 7:
        D_800A9478.unk10A = 4;
        break;
    case 2:
        D_8015A1D8.unk4 = 1;
        if (D_800A9478.unk104 & 0x80) {
            if (D_800A9478.unk104 & 1) {
                func_801347B0_ovl3(0, D_800BD5A8[D_800BD5A1].unk2[1], D_800BD5A8[D_800BD5A1].unkA[1]);
                func_801347B0_ovl3(1, D_800BD5A8[D_800BD5A1].unk2[2], D_800BD5A8[D_800BD5A1].unkA[2]);
                func_801347B0_ovl3(2, D_800BD5A8[D_800BD5A1].unk2[0], D_800BD5A8[D_800BD5A1].unkA[0]);
                D_800A4038[3] = -1;
            } else {
                func_801347B0_ovl3(0, D_800BD5A8[D_800BD5A1].unk2[1], D_800BD5A8[D_800BD5A1].unkA[1]);
                func_801347B0_ovl3(1, D_800BD5A8[D_800BD5A1].unk2[2], D_800BD5A8[D_800BD5A1].unkA[2]);
                func_801347B0_ovl3(2, D_800BD5A8[D_800BD5A1].unk2[3], D_800BD5A8[D_800BD5A1].unkA[3]);
                func_801347B0_ovl3(3, D_800BD5A8[D_800BD5A1].unk2[0], D_800BD5A8[D_800BD5A1].unkA[0]);
            }
        } else {
            func_801347B0_ovl3(0, D_800BD5A8[D_800BD5A1].unk2[0], D_800BD5A8[D_800BD5A1].unkA[0]);
            func_801347B0_ovl3(1, D_800BD5A8[D_800BD5A1].unk2[1], D_800BD5A8[D_800BD5A1].unkA[1]);
            if (D_800A9478.unk104 & 0x20E) {
                func_801347B0_ovl3(2, D_800BD5A8[D_800BD5A1].unk2[2], D_800BD5A8[D_800BD5A1].unkA[2]);
                if (D_800A9478.unk104 & 0x202) {
                    func_801347B0_ovl3(3, D_800BD5A8[D_800BD5A1].unk2[3], D_800BD5A8[D_800BD5A1].unkA[3]);
                } else {
                    D_800A4038[3] = -1;
                }
            } else {
                D_800A4038[2] = D_800A4038[3] = -1;
            }
        }
        break;
    case 0xF:
        if (D_800A9478.unk104 & 2) {
            func_80134760_ovl3(0, 0, 1);
            func_80134760_ovl3(1, 1, 1);
            func_80134760_ovl3(2, 2, 2);
            func_80134760_ovl3(3, 3, 2);
        } else {
            func_80134760_ovl3(0, 0, 1);
            func_80134760_ovl3(1, 1, 2);
        }
        if (D_800F2954 < 2) {
            D_8015A1D8.unk14[1].unk62 = 2;
            D_8015A1D8.unk4 = 1;
        }
        break;
    default:
        D_800457AC = D_800A10E4.unk30;
        n = 1;
        if (((D_800A9478.unk104 & 0x80000) && D_800A9478.unk112 == 2) || D_800A10E4.unk14 != 1) {
            a = D_800A9478.unk116;
            b = D_800A9478.unk118;
        } else {
#ifdef TARGET_PC
            /* PC: the rows are D_800A84F8 (see above). */
            a = D_800A84F8[D_800457AC].unk6;
            b = D_800A84F8[D_800457AC].unk7;
#else
            a = D_800A84F0.unk8[D_800457AC].unk6;
            b = D_800A84F0.unk8[D_800457AC].unk7;
#endif
        }
        if (func_801091F0_ovl3() == 3) {
            if (D_800457AC == D_800A9478.unk112 - 2) {
                D_800AA050.unk34 = D_80097EC0.unk8;
            } else {
                D_800AA050.unk34 = -1;
            }
        }
        if (D_800A9478.unk104 & 0x11) {
            if (D_800A9478.unk128[a].unk3 != 0) {
                func_80134760_ovl3(0, a, n);
                n++;
            } else {
                func_80134760_ovl3(0, a, 0);
            }
            if (D_800A9478.unk128[b].unk3 != 0) {
                func_80134760_ovl3(1, b, n);
                n++;
            } else {
                func_80134760_ovl3(1, b, 0);
            }
        } else {
            if (D_800A9478.unk128[a * 2].unk3 != 0) {
                func_80134760_ovl3(0, a * 2, n);
                n += D_800A9478.unk128[a * 2].unk3 == 2;
                func_80134760_ovl3(1, a * 2 + 1, n);
                n++;
            } else {
                func_80134760_ovl3(0, a * 2, 0);
                func_80134760_ovl3(1, a * 2 + 1, 0);
            }
            if (D_800A9478.unk128[b * 2].unk3 != 0) {
                func_80134760_ovl3(2, b * 2, n);
                n += D_800A9478.unk128[b * 2].unk3 == 2;
                func_80134760_ovl3(3, b * 2 + 1, n);
                n++;
            } else {
                func_80134760_ovl3(2, b * 2, 0);
                func_80134760_ovl3(3, b * 2 + 1, 0);
            }
        }
        if (D_800F2954 < n - 1 ||
            ((D_800A9478.unk104 & 0x80000) && D_800A9478.unk112 == 2 && n == 1)) {
            D_8015A1D8.unk14[1].unk62 = n - 1;
            D_8015A1D8.unk4 = 1;
        }
        break;
    case 8:
        break;
    }
}
