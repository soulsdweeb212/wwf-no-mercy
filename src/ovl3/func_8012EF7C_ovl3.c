#include "common.h"

#ifdef TARGET_PC
/* PC: an entry's +0x64 is its definition, MenuEntryDef; the entries are port_decls.h's MenuEntry (0xA0 bytes on the
 * PC: its addresses from N64 +0x64 on take 8); a screen is MenuScreen (its entries at +0x14 are a pointer, 8 bytes). */
typedef MenuEntryDef ItemDef;
typedef MenuEntry Part;
typedef MenuScreen Menu;
#else
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0xA];
    u8 unkE;
    u8 unkF;
} ItemDef;

typedef struct {
    u8 pad0[0x40];
    f32 unk40;
    f32 unk44;
    s16 unk48;
    u16 unk4A;
    s8 unk4C;
    s8 unk4D;
    s8 unk4E;
    s8 unk4F;
    s16 unk50;
    u8 pad52[4];
    u8 unk56;
    u8 pad57[3];
    u16 unk5A;
    u16 unk5C;
    u16 unk5E;
    u16 unk60;
    u16 unk62;
    ItemDef *unk64;
    s32 unk68;
    u8 pad6C[8];
    s16 unk74;
    s16 unk76;
    s16 unk78;
    s16 unk7A;
    u8 pad7C[0xC];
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
    u16 unk0;
    u8 unk2;
    u8 unk3;
    u8 pad4[8];
} Slot;

#ifndef TARGET_PC /* on PC, port_decls.h defines Stable, the rows of D_800A9990 */
typedef struct {
    u8 pad0[0x38];
} Stable;
#endif

typedef struct {
    u8 pad0[0x100];
    s8 unk100;
    u8 pad101[3];
    s32 unk104;
    s16 unk108;
    s16 unk10A;
    s16 unk10C;
    s16 unk10E;
    s16 unk110;
    s16 unk112;
    s16 unk114;
    s16 unk116;
    s16 unk118;
    s16 unk11A;
    s16 unk11C;
    s16 unk11E;
    s16 unk120;
    u8 pad122[2];
#ifdef TARGET_PC
    /* PC: port_decls.h's MatchRules.chosenRow: which row, as a number (MATCH_ROW_MAIN, MATCH_ROW_OVL3). */
    s32 unk124;
#else
    Stable *unk124;
#endif
    Slot unk128[50];
    u8 unk380[16];
    u8 unk390[16];
} Game;

typedef struct {
    u16 unk0[2];
    u8 unk4[2];
    u8 pad6[0x12];
} Entrant;

typedef struct {
    u8 pad0[0x50];
    Entrant unk50[1];
    u8 pad68[0x1C4 - 0x68];
    s32 unk1C4;
} Match;

extern Game D_800A9478;
extern Match D_800A8788;

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AE38 */
s32 func_8000AE38(s32);
#endif
void func_8010ABD8_ovl3(s32, s32, s32);
void func_8010AC34_ovl3(s32, s32, s32);

/* func_8012EF7C_ovl3 - name: fillSlotsFromSavedTeams()
 *
 * Fills the match slots for the kind in D_800A8788 +0x1C4 (low 7 bits): kind 0 resets the team bytes (+0x380, +0x390)
 * and gives every slot wrestler func_8000AE38(1); kind 0x40 sets the count (+0x112) to 2; kinds 0x11 to 0x15 take the
 * saved wrestlers of team 2, 4, 6, 8 or 10 (D_800A8788 +0x50) into the slots (func_8010AC34_ovl3). When none is
 * found, falls back to kind 0x40.
 *
 * Terms:
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 *
 * Worth knowing:
 *   - That +0x380 holds a team number for each saved wrestler is inferred.
 */
void func_8012EF7C_ovl3(void) {
    s32 n = 0;
    s32 kind = D_800A8788.unk1C4 & 0x7F;
    s32 team;
    s32 i;
    s32 k;

    if (kind == 0) {
        for (i = 0; i < D_800A9478.unk112; i++) {
            D_800A9478.unk380[i] = 0xF;
            D_800A9478.unk390[i] = i;
        }
        n = D_800A9478.unk112;
        if (D_800A9478.unk104 & 2) {
            n *= 2;
        }
        for (i = 0; i < n; i++) {
            func_8010ABD8_ovl3(i, func_8000AE38(1), 0);
        }
    } else if (kind == 0x40) {
        D_800A9478.unk112 = 2;
    } else {
        switch (kind) {
        case 0x11:
            team = 2;
            n = 2;
            break;
        case 0x12:
            team = 4;
            break;
        case 0x13:
            team = 6;
            n = 2;
            break;
        case 0x14:
            team = 8;
            break;
        case 0x15:
            team = 10;
            n = 2;
            break;
        default:
            team = -1;
            break;
        }
        if (n == 2) {
            D_800A9478.unk116 = D_800A9478.unk118 = -1;
            for (i = 0; i < D_800A9478.unk114; i++) {
                if (D_800A9478.unk380[i] == team) {
                    if (D_800A9478.unk116 >= 0) {
                        D_800A9478.unk118 = i;
                        break;
                    }
                    D_800A9478.unk116 = i;
                }
            }
            if (D_800A9478.unk116 < 0 || D_800A9478.unk118 < 0) {
                n = 0;
            }
        } else {
            for (i = 0; i < D_800A9478.unk114; i++) {
                if (team < 0 || D_800A9478.unk380[i] == team) {
                    if (D_800A8788.unk1C4 & 0x80) {
                        k = D_800A9478.unk390[n];
                    } else {
                        k = D_800A9478.unk390[n] = i;
                    }
                    if (D_800A9478.unk104 & 2) {
                        func_8010AC34_ovl3(n * 2, D_800A8788.unk50[k].unk0[0], D_800A8788.unk50[k].unk4[0]);
                        func_8010AC34_ovl3(n * 2 + 1, D_800A8788.unk50[k].unk0[1], D_800A8788.unk50[k].unk4[1]);
                    } else {
                        func_8010AC34_ovl3(n, D_800A8788.unk50[k].unk0[0], D_800A8788.unk50[k].unk4[0]);
                    }
                    n++;
                }
            }
            if (n == 2) {
                D_800A9478.unk116 = D_800A9478.unk390[0];
                D_800A9478.unk118 = D_800A9478.unk390[1];
            }
        }
        if (n == 0) {
            D_800A8788.unk1C4 = 0x40;
            D_800A9478.unk112 = 2;
            D_800A9478.unk116 = D_800A9478.unk118 = -1;
            for (i = 0; i < D_800A9478.unk114; i++) {
                if (D_800A9478.unk380[i] >= 11 && D_800A9478.unk380[i] <= 13) {
                    D_800A9478.unk380[i] = 14;
                }
            }
        } else {
            D_800A9478.unk112 = n;
        }
    }
}
