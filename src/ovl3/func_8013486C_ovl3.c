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
    u16 count;
    char name[0x36];
} Team;

typedef struct {
    u8 pad0[4];
    u8 unk4[4];
} Pads;

extern Game D_800A9478;
#ifdef TARGET_PC
/* PC: D_800A99B4[team] is the count at +0x24 of row team of D_800A9990 (port_decls.h's Stable). */
extern Stable D_800A9990[12];
#else
extern Team D_800A99B4[12];
#endif
extern Pads D_8009ED20;
extern u16 D_800BD4D0[];
extern u8 D_800A9358[];

#ifndef TARGET_PC /* on PC, port_decls.h declares func_8000AEC8 */
s32 func_8000AEC8(s32, s32);
#endif
s32 func_80036110(void);
void func_80134698_ovl3(s32, s32, s32);
void func_80134760_ovl3(s32, s32, s32);
s32 func_80134830_ovl3(s32);

/* func_8013486C_ovl3 - name: fillEntrants()
 *
 * Fills the entrants list (D_800BD4D0 ids, D_800A9358 costumes) from the match slots: 4 wrestlers when +0x114 is 4;
 * with rule flags 0x50000 all +0x114 of them; otherwise the first 4 and then, team by team (12 teams,
 * teamMemberId), a random member not yet listed, with a random costume of two, until +0x114 are listed.
 *
 * Terms:
 *   rule flags   the s32 at D_800A9478 + 0x104; bit 1 (2) is read as two slots a side, a team match (inferred).
 *   match slots  the 50 rows of 0xC bytes at D_800A9478 + 0x128: +0x0 a wrestler, +0x2 his costume in the low two bits,
 *                +0x3 a team or side byte (inferred).
 */
void func_8013486C_ovl3(void) {
    u16 list[44];
    Slot *p = D_800A9478.unk128;
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    s32 team;
    s32 id;
    s32 a;
    s32 b;

    if (D_800A9478.unk114 == 4) {
        for (i = 0; i < 4; i++, p++) {
            func_80134698_ovl3(i, i, 0);
            D_800BD4D0[i] = p->unk0;
            D_800A9358[i] = p->unk2;
        }
    } else if (D_800A9478.unk104 & 0x50000) {
        for (i = 0; i < D_800A9478.unk114; i++) {
            D_800BD4D0[i] = p[i].unk0;
            D_800A9358[i] = p[i].unk2;
        }
        for (j = 0, i = 0; i < 4; i++) {
            if (D_800A9478.unk104 & 0x10000) {
                func_80134760_ovl3(i, j, D_800A9478.unk128[i].unk3);
                j += D_8009ED20.unk4[i];
            } else {
                func_80134698_ovl3(i, i, 0);
            }
        }
    } else {
        for (i = 0; i < 4; i++, p++) {
            D_800BD4D0[i] = p->unk0;
            D_800A9358[i] = p->unk2;
            func_80134698_ovl3(i, i, 0);
        }
        i = 4;
        team = 0;
        while (i < D_800A9478.unk114) {
            n = 0;
#ifdef TARGET_PC
            /* PC: the count of row team (see above). */
            for (j = 0; j < D_800A9990[team].count; j++) {
#else
            for (j = 0; j < D_800A99B4[team].count; j++) {
#endif
                id = func_8000AEC8(team, j);
                if (func_80134830_ovl3(id) != 0 && id != D_800BD4D0[0] && id != D_800BD4D0[1] && id != D_800BD4D0[2] && id != D_800BD4D0[3]) {
                    list[n++] = id;
                }
            }
            for (j = 0; j < n; j++) {
                a = func_80036110() % n;
                b = func_80036110() % n;
                id = list[a];
                list[a] = list[b];
                list[b] = id;
            }
            for (j = 0; j < n; j++) {
                for (k = 0; k < i; k++) {
                    if (list[j] == D_800BD4D0[k]) {
                        break;
                    }
                }
                if (k == i) {
                    D_800BD4D0[i] = list[j];
                    D_800A9358[i] = func_80036110() % 2;
                    i++;
                    break;
                }
            }
            team++;
            team %= 12;
        }
    }
}
